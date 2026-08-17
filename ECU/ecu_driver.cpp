/*
Purpose: To drive the main loop of the inverter and support recruit made control
*/
#include "ecu_driver.hpp"

int ecu_main_loop(){

    // Create ECU Object and set parameters
    ECU_object_t ecu_object{};
    ecu_object.can_address = 0x242;
    ecu_object.comm_cycle = 50;

    // Create objects for sending and recieving a datagram
    Datagram_t<AMK_SetPoints_t> sending_datagram{}; 
    Datagram_t<AMK_ActualValues_t> recv_datagram{}; 

    // Create a socket to communicate with the inverter.
    int socket = CreateBroadcastSocket();
    if (socket < 0) {
        cerr << "ECU failed to create socket, thread exiting" << strerror(errno) << endl;
        return 1;
    }
    
    int clock = 0;
    while (gui_running.load()){

        // refresh inputs from gui.
        ecu_object.local_inputs = gui_inputs.load();
        
        // if 50 ms, then act
        if (clock >= ecu_object.comm_cycle){

            //recieve any datagram from the inverter - keep refreshing so that it logs the newest datagram that arrived.
            bool latest_packet = false;
            while (true) {
                recv_result_e result = recv_packet(socket, recv_datagram);

                if (result == recv_result_e::NoData) {
                    break;
                }
                if (result == recv_result_e::Error) {
                    cerr << "ECU erorr in datagram recieved" << strerror(errno) << endl;
                    continue;
                }
                latest_packet = true;
            }

            if (latest_packet){
                // Check if Address is correct then actually read values, otherwise drop.
                if (recv_datagram.can_address == ecu_object.can_address){
                    ecu_object.actual_values = recv_datagram.payload;

                    // give to gui
                    gui_display.store(ecu_object.actual_values);
                }
            }

            // Process using control structure
            ecu_object.set_points = control(&ecu_object.local_inputs, &ecu_object.actual_values);

            // Create datagram to send to the inverter
            unsigned int can_address = 0x183;
            sending_datagram.can_address = can_address;
            sending_datagram.payload = ecu_object.set_points;

            // Send the control packet to the inverter
            if (send_packet(socket, sending_datagram) == false){
                cerr << "ECU sendto INVRTER failed: " << strerror(errno) << endl;
            }

        }
        else{
            clock +=1;
        } 

        // sleep for a millisecond
        this_thread::sleep_for(chrono::milliseconds(1));
    }

    // close the socket if the gui is closed
    close(socket);
    return 0;
}