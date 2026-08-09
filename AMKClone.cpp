#include "AMKClone.hpp"
using namespace std;
std::atomic<bool> gui_running{true};
std::atomic<USER_INPUT_STRUCT_t> gui_inputs{}; 


int launch_python(FILE*& pipe){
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