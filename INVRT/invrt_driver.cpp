/*
Purpose: To drive the main loop of the inverter
*/
#include "invrt_driver.hpp"

int invrt_main_loop(){

    // Create inverter Object and set parameters
    INVRT_object_t invrt_object{};
    invrt_object.can_address = 0x183;
    invrt_object.comm_cycle = 50;

    // Create objects for sending and recieving a datagram
    Datagram_t<AMK_SetPoints_t> recv_datagram{}; 
    Datagram_t<AMK_ActualValues_t> sending_datagram{};
 
    // Create a socket to communicate with the ecu.
    int socket = CreateBroadcastSocket();
    if (socket < 0) {
        cerr << "INVRT failed to create socket, thread exiting" << endl;
        return 1;
    }


    int clock = 0;
    while (gui_running.load()){

        // if 50 ms, then act
        if (clock >= invrt_object.comm_cycle){

            //recieve any datagram from the ecu - keep refreshing so that it logs the newest datagram that arrived.
            bool latest_packet = false;
            while (true) {
                recv_result_e result = recv_packet(socket, recv_datagram);

                if (result == recv_result_e::NoData) {
                    break;
                }

                if (result == recv_result_e::Error) {

                    // if there is an error in recvieving a datapacket - set all the error and wanrning bits
                    AMK_Status_Struct_t status = AMK_Status_2_AMK_Status_Struct(invrt_object.actual_values.AMK_Status);
                    status.AMK_bError = 1;
                    status.AMK_bWarn = 1;
                    invrt_object.actual_values.AMK_Status = AMK_Status_Struct_2_AMK_Status(status);
                    // custom error code
                    invrt_object.actual_values.AMK_ErrorInfo = 0x101;
                    continue;  
                }
                latest_packet = true;
            }

            if (latest_packet){
                // Check if Address is correct then actually read values, otherwise drop.
                if (recv_datagram.can_address == invrt_object.can_address){
                    invrt_object.set_points = recv_datagram.payload;
                }
            }

            // Update Status of the inverter from control word
            update_status(&invrt_object,invrt_object.set_points.AMK_Control);

            // if the behaviour is incorrect - set a warning
            if (invrt_object.actual_values.AMK_Status != 121){
                AMK_Status_Struct_t status = AMK_Status_2_AMK_Status_Struct(invrt_object.actual_values.AMK_Status);
                status.AMK_bError = 1;
                status.AMK_bWarn = 1;
                invrt_object.actual_values.AMK_Status = AMK_Status_Struct_2_AMK_Status(status);
                invrt_object.actual_values.AMK_ErrorInfo = 0x102;
            }
  
             // Create datagram to send to the ecu
            unsigned int CAN_Address = 0x242;
            sending_datagram.can_address = CAN_Address;
            sending_datagram.payload = invrt_object.actual_values;

            // Send the status packet to the ecu
            if (send_packet(socket, sending_datagram) == false){
                cerr << "INVERTER sendto ECU failed: " << strerror(errno) << endl;
            }

            clock = 0;
        }
        else{
            clock += 1;
        }

        // if the status is not correct set value to 0 - so that nothing can happen
        if (invrt_object.actual_values.AMK_Status != 121){
            invrt_object.set_points.AMK_TargetVelocity = 0;
            invrt_object.set_points.AMK_TorqueLimitPositive = 0;
            invrt_object.set_points.AMK_TorqueLimitNegative = 0;
        }

        // calculate the rpm
        invrt_object.actual_values.AMK_ActualVelocity = calculate_rpm(&invrt_object);

        this_thread::sleep_for(chrono::milliseconds(1));
    }
    
    // close socket if incorrect
    close(socket);
    return 0;
}