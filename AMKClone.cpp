/*
AMKClone - Main script for the AMKClone Project.
Purpose: Launch and Managed Threads for ECU, INVERTER and the GUI.
*/

#include "AMKClone.hpp"
using namespace std; 

// Global objects - used for gui. Atomics for parallel thread access.
std::atomic<bool> gui_running{true};
std::atomic<USER_INPUT_STRUCT_t> gui_inputs{}; 
std::atomic<AMK_ActualValues_t> gui_display{}; 
const char* FIFO_PATH = "/tmp/gui_display_fifo";
FILE* gui = nullptr; 

void display_update() {

    // Open pipe
    int fd = open(FIFO_PATH, O_WRONLY);
    if (fd < 0) {
        std::cerr << "Failed to open FIFO for writing\n";
        return;
    }

    // Load values returned from the ECU whilst gui is running
    while (gui_running.load()) {    
        AMK_ActualValues_t values = gui_display.load();

        char buf[256];
        // Print to buffer and then write to pipe
        int len = snprintf(buf, sizeof(buf), "%hu,%hd,%hd,%hd\n",
            values.AMK_Status,
            values.AMK_ActualVelocity,
            values.AMK_ErrorInfo,
            values.Reserve);

        ssize_t written = write(fd, buf, len);
        if (written < 0) {
            break; 
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    // Close pipe 
    close(fd);
}


void handle_shutdown(int) {
    // Change Gui running state and close GUI.
    gui_running.store(false);
    if (gui) {
        pclose(gui);
    }
}


int launch_python() {
    mkfifo(FIFO_PATH, 0666);

    gui = popen("python -u GUI/gui.py", "r");
    if (!gui) {
        std::cerr << "Failed to launch Python script\n";
        return 1;
    }
    return 0;
}

/**
 * @brief Main Function of the program. Intention is to launch all threads, the gui and handle communication.
 * @return Status of Script.
 */
int main() {

    // Handle Shutdown if terminal is cause of shutdown
    std::signal(SIGINT, handle_shutdown);

    // Creating Inverter Thread
    thread invrt(invrt_main_loop);

    // Creating ECU Thread
    thread ecu(ecu_main_loop);

    // Creating thread to update display values
    thread display_updater(display_update);

    // Launch python GUI
    if (launch_python() == 0) {

        // read input from the GUI and update the atomic variable so that ECU can read it.
        char buffer[256];
        while (fgets(buffer, sizeof(buffer), gui) != nullptr) {
            char* token = strtok(buffer, ",");

            USER_INPUT_STRUCT_t inputs;
            inputs.RTD = (atoi(token) != 0);
            token = strtok(nullptr, ",");
            inputs.Throttle = atoi(token);

            // Store in atomic
            gui_inputs.store(inputs);  

        }

        // Close file pointer (GUI will have closed by here)
        pclose(gui);
        gui = nullptr;
    }

    // notify threads of GUI close
    gui_running.store(false); 

    // Wait for Threads to Finish
    if (display_updater.joinable()) {
        display_updater.join();
    }

    if (ecu.joinable()){
        ecu.join();
    }
    
    if (invrt.joinable()){
        invrt.join();
    }

    // Exit Program 
    return 0;
}