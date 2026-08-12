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
    INVRT_OBJ.COMMCYCLE = 50;

    Datagram_t<AMK_SetPoints_t> toRecv{}; 
    Datagram_t<AMK_ActualValues_t> toSend{};
 

    int clock = 0;
    while (gui_running.load()){
        if (clock >= INVRT_OBJ.COMMCYCLE){

            // Recieve Data Packet
            bool latest_packet = false;
            while (true) {
                recv_result_e result = recv_packet(socket, toRecv);

                if (result == recv_result_e::NoData) {
                    break;
                }

                if (result == recv_result_e::Error) {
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
                if (toRecv.can_address == INVRT_OBJ.CAN_Address){
                    INVRT_OBJ.SetPoints = toRecv.payload;
                }
            }

            // Update Status
            update_status(&INVRT_OBJ,INVRT_OBJ.SetPoints.AMK_Control);

            // Process / Do actual Behaviour
            if (INVRT_OBJ.ActualValues.AMK_Status != 121){
                print("MOTOR NOT ENERGISED");

                AMK_Status_Struct_t status = AMK_Status_2_AMK_Status_Struct(INVRT_OBJ.ActualValues.AMK_Status);
                status.AMK_bError = 1;
                status.AMK_bWarn = 1;
                INVRT_OBJ.ActualValues.AMK_Status = AMK_Status_Struct_2_AMK_Status(status);
                INVRT_OBJ.ActualValues.AMK_ErrorInfo = 0x102;
            }

  
            // Create Packet
            unsigned int CAN_Address = 0x242;
            toSend.can_address = CAN_Address;
            toSend.payload = INVRT_OBJ.ActualValues;

            // Send
            if (send_packet(socket, toSend) == false){
                std::cerr << "INVERTER sendto ECU failed: " << std::strerror(errno) << std::endl;
            }

            clock = 0;
        }
        else{
            clock += 1;
        }

        if (INVRT_OBJ.ActualValues.AMK_Status != 121){
            INVRT_OBJ.SetPoints.AMK_TorqueLimitPositive = 0;
        }
        INVRT_OBJ.ActualValues.AMK_ActualVelocity = calculate_rpm(&INVRT_OBJ);

    
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    
    print("INVRT Shutting Down");
    close(socket);
    return 0;
}