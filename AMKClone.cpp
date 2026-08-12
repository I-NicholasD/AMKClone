/*
AMKClone - Main script for the AMKClone Project.
Written and Designed by: Nicholas Davies - 2026 Chief Engineer
Help for control system: Vinh Phuc (Peter) Truong, Performance engineer.

Purpose: Launch and Managed Threads for ECU, INVERTER and the GUI.
*/

#include "AMKClone.hpp"

// Global objects - used for gui. Atomics for parallel thread access.
atomic<bool> gui_running{true};
atomic<user_input_t> gui_inputs{}; 
atomic<AMK_ActualValues_t> gui_display{}; 
const char* FIFO_PATH = "/tmp/gui_display_fifo";
FILE* gui = nullptr; 

void display_update() {

    // Open pipe
    int fd = open(FIFO_PATH, O_WRONLY);
    if (fd < 0) {
        cerr << "Failed to open FIFO for writing" << endl;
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

        this_thread::sleep_for(chrono::milliseconds(50));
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

    gui = popen("python3 -u GUI/gui.py", "r");
    if (!gui) {
        cerr << "Failed to launch Python script" << endl;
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
    signal(SIGINT, handle_shutdown);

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

            user_input_t inputs;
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