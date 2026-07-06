CC = g++
CFLAGS = -Wall -O2

Files = AMKClone.cpp Helpers/io_helper.cpp
OUTPUT = AMKClone

run: clean build
	./$(OUTPUT)

build:
	$(CC) $(CFLAGS) $(Files) -o $(OUTPUT)

clean:
	rm -f $(OUTPUT)
