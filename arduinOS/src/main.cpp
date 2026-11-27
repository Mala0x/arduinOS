#include <Arduino.h>

void command_line_execution(char* command_line_input) {
  // This function does not return anything it just looks at the command line input and delegates that 
  // to the correct function
} // Check if this is not better as a singleton class...

struct File {
  char* name;
  void* file_contents;
}; // This is a struct of how each file is formed and this will be in the file alloc table and this is how you interface with files

class FileSystem {
  public:
    void create_file(char* file_name);
    void get_file(char* file_name); // Need to change return type eventually
    void remove_file(char* file_name); // Need to change return type eventually
    uint32_t get_available_storage();
  private:
    static void* file_alloc_table; // This datatype will change, even tho this should be a singleton static enforces that you will always operate on the same FAT
};

// Variables that should be implemented
// CHAR (1 byte)
// INT (2 bytes)
// FLOAT (4 bytes)
// STRING (null-terminated variable size)

struct Variable {
  char* name;
  void* type; // Change this eventually to a enum with the above datatypes
}

class MemoryManagementUnit {
  public:
    void store_variable(); // Takes the variable from stack to memory
    void get_variable(); // Takes the variable from memory to stack
    void delete_variable(); // Deletes variable from memory
  private:
    static void* memory_table; // This datatype will probably also change, even tho this should be a singleton static enforces that you will always operate on the same mem_table
};

void setup(void) {
  // Setup operating system
}

void loop(void) {
  // Setup loop for operating system
}