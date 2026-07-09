#include "AMKClone.hpp"
using namespace std;

int main() {
  print("Starting AMKClone");

  // Creating Inverter Thread
  thread invrt(invrt_main_loop);

  // Creating ECU Thread
  thread ecu(ecu_main_loop);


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