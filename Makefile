CC = g++
CFLAGS = -Wall -O2 -std=c++20

Files = AMKClone.cpp HELPERS/io_helper.cpp HELPERS/communications.cpp HELPERS/socket_helper.cpp ECU/ecu_driver.cpp ECU/control.cpp INVRT/invrt_driver.cpp INVRT/invrt_behaviour.cpp
OUTPUT = AMKClone

GUIFILES = GUI/test.py

run: clean build
	./$(OUTPUT)
	

build:
	$(CC) $(CFLAGS) $(Files) -o $(OUTPUT)

clean:
	rm -f $(OUTPUT)
