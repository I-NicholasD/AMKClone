#include "ecu_driver.hpp"

// Thread Representing the main driving loop of the ECU - MoTec M130
int ecu_main_loop(){
    print("ECU Driver Started");

    int socket = CreateBroadcastSocket();
    if (socket < 0) {
        print("[ECU] failed to create socket, thread exiting");
        return 1;
    }
    
    ECU_object_t ECU_Object{};
    ECU_Object.CAN_Address = 0x242;
    ECU_Object.COMMCYCLE = 50;
    
    Datagram_t<AMK_SetPoints_t> toSend{}; 
    Datagram_t<AMK_ActualValues_t> toRecv{}; 
    
    int clock = 0;
    while (gui_running.load()){

        // Refresh INPUTS
        ECU_Object.local_inputs = gui_inputs.load();
        
        
        if (clock >= ECU_Object.COMMCYCLE){

            //Recieve Packets
            bool latest_packet = false;
            while (true) {
                RecvResult result = recvPacket(socket, toRecv);

                if (result == RecvResult::NoData) {
                    break;
                }
                if (result == RecvResult::Error) {
                    print("ERROR IN PACKET RECEIVED");
                    continue;
                }
                latest_packet = true;
            }

            if (latest_packet){
                // Check if Address is correct then actually read values, otherwise drop.
                if (toRecv.CAN_Address == ECU_Object.CAN_Address){
                    ECU_Object.ActualValues = toRecv.payload;

                    // give to gui
                    gui_display.store(ECU_Object.ActualValues);

                    std::cout << "\nRECIEVED VALUES " << std::endl;
                    std::cout << "Status: " << ECU_Object.ActualValues.AMK_Status << " (binary: " << std::bitset<16>(ECU_Object.ActualValues.AMK_Status) << ")" << std::endl;
                    std::cout << "AMK_ActualVelocity: " <<  ECU_Object.ActualValues.AMK_ActualVelocity << std::endl;
                    std::cout << "AMK_ErrorInfo: " << ECU_Object.ActualValues.AMK_ErrorInfo << " (0x" << std::hex << ECU_Object.ActualValues.AMK_ErrorInfo << std::dec << ")" << std::endl;
                    std::cout << "" << std::endl;
                }
            }

            // Process
            ECU_Object.SetPoints = control(ECU_Object.local_inputs);

            // Create Packet
            unsigned int CAN_Address = 0x183;
            toSend.CAN_Address = CAN_Address;
            toSend.payload = ECU_Object.SetPoints;

            /*
            std::cout << "Control: " << toSend.payload.AMK_Control 
            << " (binary: " << std::bitset<16>(toSend.payload.AMK_Control) << ")" 
            << std::endl;
            */
                    
            // Send
            if (sendPacket(socket, toSend) == false){
                std::cerr << "ECU sendto INVRTER failed: " << std::strerror(errno) << std::endl;
            }

            clock = 0;
            
        }
        else{
            clock +=1;
        } 

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    
    print("ECU Shutting Down");
    close(socket);
    return 0;
}