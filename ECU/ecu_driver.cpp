#include "ecu_driver.hpp"

// Thread Representing the main driving loop of the ECU - MoTec M130
int ecu_main_loop(){
    print("ECU Driver Started");

    int socket = CreateBroadcastSocket();
    if (socket < 0) {
        std::cerr << "[ECU] failed to create socket, thread exiting"
                    << std::endl;
        return 1;
    }

    /*
    while (true){
        std::string msg = ReceiveOne(socket);
        if (!msg.empty()) {
            std::cout << "[ECU received] " << msg << std::endl;
        }

        std::string out = " Test ";
        BroadcastMessage(socket, out);

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    */


    

    close(socket);
    return 0;
}