#include "invrt_driver.hpp"

// Thread Representing the main driving loop of the Inverter - AMK Motion FSAE RACING KIT Inverter 
int invrt_main_loop(){
    print("INVRT DRIVER Started");

   int socket = CreateBroadcastSocket();
    if (socket < 0) {
        print("[INVRT] failed to create socket, thread exiting");
        return 1;
    }


    int clock = 0;
    while (g_running.load()){
        
        if (clock == COMMCYCLE){

            /*
            std::string msg = ReceiveOne(socket);
            if (!msg.empty()) {
                std::cout << "\r[INVRT received] " << msg << std::endl;

                if (msg == "SHUTDOWN"){
                    print("INVRT SHUTTING DOWN");
                    break;
                }
            }

            */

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