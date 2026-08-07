#include "ecu_driver.hpp"

// Thread Representing the main driving loop of the ECU - MoTec M130
int ecu_main_loop(){
    print("ECU Driver Started");

    int socket = CreateBroadcastSocket();
    if (socket < 0) {
        print("[ECU] failed to create socket, thread exiting");
        return 1;
    }
    
    USER_INPUT_STRUCT_t local_inputs;
    AMK_SetPoints_t PacketToSend;
    
    int clock = 0;
    while (g_running.load()){

        // Refresh INPUTS
        local_inputs = INPUTS.load();
        
        
        if (clock >= COMMCYCLE && local_inputs.RTD == 1){
            
            /*
            std::string msg = ReceiveOne(socket);
            if (!msg.empty()) {
                std::cout << "[ECU received] " << msg << std::endl;
            }

            std::string out = " Test ";
            BroadcastMessage(socket, out);
            */

            PacketToSend = control(local_inputs);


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