#include "ecu_driver.hpp"

// Thread Representing the main driving loop of the ECU - MoTec M130
int ecu_main_loop(){
    print("ECU Driver Started");

    int RTD = 0;

    int socket = CreateBroadcastSocket();
    if (socket < 0) {
        print("[ECU] failed to create socket, thread exiting");
        return 1;
    }
    
    
    while (true){
        /*
        std::string msg = ReceiveOne(socket);
        if (!msg.empty()) {
            std::cout << "[ECU received] " << msg << std::endl;
        }
        */

        /*
        std::string out = " Test ";
        BroadcastMessage(socket, out);
        std::this_thread::sleep_for(std::chrono::milliseconds(COMMCYCLE));
        */
    }
    


    

    close(socket);
    return 0;
}