#include "invrt_driver.hpp"

// Thread Representing the main driving loop of the Inverter - AMK Motion FSAE RACING KIT Inverter 
int invrt_main_loop(){
    print("INVRT DRIVER Started");

    int socket = CreateBroadcastSocket();
    if (socket < 0) {
        std::cerr << "[INVRT] failed to create socket, thread exiting"
                   << std::endl;
        return 1;
    }

    while (true){
        std::string msg = ReceiveOne(socket);
        if (!msg.empty()) {
            std::cout << "[INVRT received] " << msg << std::endl;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    

    close(socket);
    return 0;
}