#include "invrt_driver.hpp"

// Thread Representing the main driving loop of the Inverter - AMK Motion FSAE RACING KIT Inverter 
int invrt_main_loop(){
    print("INVRT DRIVER Started");

   int socket = CreateBroadcastSocket();
    if (socket < 0) {
        print("[INVRT] failed to create socket, thread exiting");
        return 1;
    }

    Inverter_object_t INVRT_OBJ{};
    INVRT_OBJ.CAN_Address = 0x183;
    INVRT_OBJ.COMMCYCLE = 1000;

    Datagram_t<AMK_SetPoints_t> toRecv{}; 
    Datagram_t<AMK_ActualValues_t> toSend{}; 

    int clock = 0;
    while (gui_running.load()){
        
        if (clock == INVRT_OBJ.COMMCYCLE){

            // Recieve Data Packet
            bool latest_packet = false;
            while (recvPacket(socket, toRecv)) {
                latest_packet = true;
            }

            if (latest_packet){
                // Check if Address is correct then actually read values, otherwise drop.
                if (toRecv.CAN_Address == INVRT_OBJ.CAN_Address){
                    INVRT_OBJ.SetPoints = toRecv.payload;
                }
            }

            // Check if useful / create status values
    
            // Process


            // Send back DataPacket

            // Create Packet
            unsigned int CAN_Address = 0x242;
            toSend.CAN_Address = CAN_Address;
            toSend.payload = INVRT_OBJ.ActualValues;

            // Send
            if (sendPacket(socket, toSend) == false){
                std::cerr << "INVERTER sendto ECU failed: " << std::strerror(errno) << std::endl;
            }

            clock = 0;
        }
        else{
            clock += 1;
        }
        
    
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    
    print("INVRT Shutting Down");
    close(socket);
    return 0;
}