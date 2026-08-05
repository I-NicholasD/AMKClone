#include "AMKClone.hpp"
using namespace std;

int launch_python(FILE*& pipe){
    pipe = popen("python -u ./GUI/gui.py", "r");
    if (!pipe) {
        std::cerr << "Failed to launch Python script\n";
        return 1;
    }
    return 0;
}

int main() {
  print("Starting AMKClone");

  // Creating Inverter Thread
  //thread invrt(invrt_main_loop);

  // Creating ECU Thread
  //thread ecu(ecu_main_loop);

  USER_INPUT_STRUCT_t INPUTS; 

  FILE* pipe;
  if (launch_python(pipe) == 0) {
      char buffer[256];
      while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        char* token = strtok(buffer, ",");
        INPUTS.RTD = (atoi(token) != 0);
    
        token = strtok(nullptr, ",");
        INPUTS.Throttle = atoi(token);

        //std::cout << "RTD: " << INPUTS.RTD << ", Throttle: " << INPUTS.Throttle << "\n";
      }
      pclose(pipe);
  }

  /*

  // Wait for Threads
  if (ecu.joinable()){
    ecu.join();
  }
 
  if (invrt.joinable()){
    invrt.join();
  }

  */
  // Exit Program 
  print("Program Done");
  return 0;
}