# What is arduinOS?
ArduinOS is one of my school projects that aims to teach about how operating systems work on the lower level. This project aims to bring a bare minimum operating system like experience towards an Arduino Uno. The Arduino Uno is a restricted platform and therefore you have to make the right decisions without blowing all your available storage space. Therefore this is a great project to learn how operating system like Linux/Windows/MacOS/FreeBSD to their things but on a lower and easier level. The requirements and roadmap that are layed out in this README are directly copied and translated from the documents provided by my uni.

# Requirements
* [x] Is written in c++;
* [ ] Can read commands from the command line via the serial terminal;
* [ ] Can execute pre-written bytecode binaries (saved as files in the filesystem) on the Arduino Uno;
* [ ] Manages memory of at least 256 bytes;
* [ ] Can keep at least 25 variables of type CHAR (1 byte), INT (2 bytes), FLOAT (4 bytes) in memory, where the value can be set, read or mutated;
* [ ] Manages a filesystem the size of the available EEPROM-memory;
* [ ] Can save at least 10 files that can be read or ereased with a filename of a max 12 character (including the null terminator);
* [ ] Can display the remaining amount of available storage;
* [ ] Can track 10 different processes that can all started, paused, resumed and killed;
* [ ] Keeps track of what processes manage what variables and cleans these when the process is killed;
* [ ] Can read or write 1 file per process at the same time;
* [ ] Gives every process a stack of at least 32 bytes;

# Roadmap
* [ ] Make stubs for all functions, structs or classes that you think are needed for this project;
* [ ] Make the command line interface;
* [ ] Make the file system;
* [ ] Make the memory management unit;
* [ ] Make the process manager;
* [ ] Make the bytecode interpreter;
* [ ] Flow control, timing, file I/O & forking