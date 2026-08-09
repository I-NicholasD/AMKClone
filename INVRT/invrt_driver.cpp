#include "invrt_driver.hpp"


void update_status(Inverter_object_t* INVRT_OBJ, unsigned short AMK_Control){
    
    // Take Integer and Deconstruct into a structure
    AMK_Control_Struct_t value = AMK_Control_2_AMK_Control_Struct(AMK_Control);

    AMK_Status_Struct_t status_temp = AMK_Status_2_AMK_Status_Struct(INVRT_OBJ->ActualValues.AMK_Status);

    status_temp.AMK_bSystemReady = 1;

    if (status_temp.AMK_bSystemReady == 1 && value.AMK_bDcOn == 1){
        status_temp.AMK_bDcOn = 1;
        status_temp.AMK_bQuitDcOn = 1;
    }
    else{
        status_temp.AMK_bDcOn = 0;
        status_temp.AMK_bQuitDcOn = 0;
    }

    if (status_temp.AMK_bQuitDcOn == 1 && value.AMK_bEnable == 1 && value.AMK_bInverterOn == 1){
        status_temp.AMK_bInverterOn = 1;
        status_temp.AMK_bQuitInverterOn = 1;
    }
    else{
        status_temp.AMK_bInverterOn = 0;
        status_temp.AMK_bQuitInverterOn = 0;
    }

    if (value.AMK_bErrorReset == 1){
        status_temp.AMK_bError = 0;
        status_temp.AMK_bWarn = 0;
    }

    INVRT_OBJ->ActualValues.AMK_Status = AMK_Status_Struct_2_AMK_Status(status_temp);
}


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
        
        if (clock >= INVRT_OBJ.COMMCYCLE){

            // Recieve Data Packet
            bool latest_packet = false;
            while (true) {
                RecvResult result = recvPacket(socket, toRecv);

                if (result == RecvResult::NoData) {
                    break;
                }

                if (result == RecvResult::Error) {
                    print("ERROR IN PACKET RECEIVED");
                    AMK_Status_Struct_t status = AMK_Status_2_AMK_Status_Struct(INVRT_OBJ.ActualValues.AMK_Status);
                    status.AMK_bError = 1;
                    status.AMK_bWarn = 1;
                    INVRT_OBJ.ActualValues.AMK_Status = AMK_Status_Struct_2_AMK_Status(status);
                    INVRT_OBJ.ActualValues.AMK_ErrorInfo = 0x101;
                    continue;  
                }
                latest_packet = true;
            }


            // Check if useful / create status values
            if (latest_packet){
                // Check if Address is correct then actually read values, otherwise drop.
                if (toRecv.CAN_Address == INVRT_OBJ.CAN_Address){
                    INVRT_OBJ.SetPoints = toRecv.payload;
                }
            }

            // Update Status

            update_status(&INVRT_OBJ,INVRT_OBJ.SetPoints.AMK_Control);

            std::cout << "Status: " << INVRT_OBJ.ActualValues.AMK_Status
            << " (binary: " << std::bitset<16>(INVRT_OBJ.ActualValues.AMK_Status) << ")" 
            << std::endl;

            // Process / Do actual Behaviour
            if (INVRT_OBJ.ActualValues.AMK_Status == 121){
                print("MOTOR ENERGISED");
            }
            else{
                print("MOTOR NOT ENERGISED");

                AMK_Status_Struct_t status = AMK_Status_2_AMK_Status_Struct(INVRT_OBJ.ActualValues.AMK_Status);
                status.AMK_bError = 1;
                status.AMK_bWarn = 1;
                INVRT_OBJ.ActualValues.AMK_Status = AMK_Status_Struct_2_AMK_Status(status);
                INVRT_OBJ.ActualValues.AMK_ErrorInfo = 0x102;
            }

  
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