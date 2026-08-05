#include "invrt_driver.hpp"

// Thread Representing the main driving loop of the Inverter - AMK Motion FSAE RACING KIT Inverter 
int invrt_main_loop(){
    print("INVRT DRIVER Started");

   int socket = CreateBroadcastSocket();
    if (socket < 0) {
        print("[INVRT] failed to create socket, thread exiting");
        return 1;
    }


    while (true){
        /*std::string msg = ReceiveOne(socket);
        if (!msg.empty()) {
            std::cout << "\r[INVRT received] " << msg << std::endl;

            if (msg == "SHUTDOWN"){
                print("INVRT SHUTTING DOWN");
                break;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(COMMCYCLE));
        */    
    }
    

    close(socket);
    return 0;
}