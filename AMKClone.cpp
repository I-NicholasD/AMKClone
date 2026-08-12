#include "AMKClone.hpp"
using namespace std;

std::atomic<bool> gui_running{true};
std::atomic<USER_INPUT_STRUCT_t> gui_inputs{}; 
std::atomic<AMK_ActualValues_t> gui_display{}; 

const char* FIFO_PATH = "/tmp/gui_display_fifo";

void display_writer_loop() {
    int fd = open(FIFO_PATH, O_WRONLY);
    if (fd < 0) {
        std::cerr << "Failed to open FIFO for writing\n";
        return;
    }

    while (gui_running.load()) {
        AMK_ActualValues_t values = gui_display.load();

        char buf[256];
        int len = snprintf(buf, sizeof(buf), "%hu,%hd,%hd,%hd\n",
                            values.AMK_Status,
                            values.AMK_ActualVelocity,
                            values.AMK_ErrorInfo,
                            values.Reserve);

        ssize_t written = write(fd, buf, len);
        if (written < 0) {
            break; // reader gone (e.g. Python exited)
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    close(fd);
}

int launch_python(FILE*& pipe) {
    mkfifo(FIFO_PATH, 0666);

    pipe = popen("python -u GUI/gui.py", "r");
    if (!pipe) {
        std::cerr << "Failed to launch Python script\n";
        return 1;
    }
    return 0;
}

int main() {
  print("Starting AMKClone");

  // Creating Inverter Thread
  thread invrt(invrt_main_loop);

  // Creating ECU Thread
  thread ecu(ecu_main_loop);

  FILE* pipe;
  if (launch_python(pipe) == 0) {

    // NEW: start the writer thread once the FIFO exists and Python is launching
    thread display_writer(display_writer_loop);

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        char* token = strtok(buffer, ",");

        USER_INPUT_STRUCT_t new_inputs;
        new_inputs.RTD = (atoi(token) != 0);
        token = strtok(nullptr, ",");
        new_inputs.Throttle = atoi(token);

        gui_inputs.store(new_inputs);  

        //std::cout << "RTD: " << INPUTS.RTD << ", Throttle: " << INPUTS.Throttle << "\n";
    }
    pclose(pipe);

    // NEW: join the writer thread once the pipe/Python process ends
    if (display_writer.joinable()) {
        display_writer.join();
    }
  }

  // GUI closed
  gui_running.store(false); 

  // Wait for Threads
  if (ecu.joinable()){
    ecu.join();
  }
 
  if (invrt.joinable()){
    invrt.join();
  }

  
  // Exit Program 
  print("Program Done");
  return 0;
}