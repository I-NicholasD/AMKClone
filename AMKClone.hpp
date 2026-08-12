// Program Defined Includes
#include "HELPERS/io_helper.hpp"
#include "HELPERS/communications.hpp"
#include "INVRT/invrt_driver.hpp"
#include "ECU/ecu_driver.hpp"
#include "GUI/gui.hpp"


// Std
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <thread>
#include <atomic>
#include <sys/stat.h>
#include <fcntl.h>
#include <csignal>


// Functions

/**
 * @brief Function to write values recieved from the inverter thread to the GUI.
 * @return None
 */
void display_update();

/**
 * @brief Function to act as a signal handler to shut down the gui if terminal closes.
 * @param signal
 * @return None
 */
void handle_shutdown(int);

/**
 * @brief Function to launch Python GUI as a subprocess
 * @return Status of Creation of Subprocess.
 */
int launch_python();