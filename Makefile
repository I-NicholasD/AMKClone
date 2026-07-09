CC = g++
CFLAGS = -Wall -O2

Files = AMKClone.cpp HELPERS/io_helper.cpp ECU/ecu_driver.cpp INVRT/invrt_driver.cpp
OUTPUT = AMKClone

run: clean build
	./$(OUTPUT)

build:
	$(CC) $(CFLAGS) $(Files) -o $(OUTPUT)

clean:
	rm -f $(OUTPUT)
