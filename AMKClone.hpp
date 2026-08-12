#include "HELPERS/io_helper.hpp"
#include "HELPERS/communications.hpp"
#include "INVRT/invrt_driver.hpp"
#include "ECU/ecu_driver.hpp"
#include "GUI/gui.hpp"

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

void handle_sigint(int);
int launch_python(FILE*& pipe);
void display_writer_loop();