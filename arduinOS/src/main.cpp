#include <Arduino.h>

// TODO: change return types of functions to error codes that tell the user what has gone wrong
// maybe take some inspiration from how sdl does it things with a function that says get_last_error but idk maybe it takes to much space on this limited system

#define MAX_COMMAND_INPUT_LENGTH 128

struct command_input_s {
  int command_line_input[MAX_COMMAND_INPUT_LENGTH]; // This is just a big buffer for collecting the user command line input
  uint8_t array_size;
};

void command_line_execution(int command_line_input) { // This will go inside it's own header and has mutliple pipelined stages for its execution
  // This function does not return anything it just looks at the command line input and delegates that 
  // to the correct function

  static command_input_s command_input = { {0}, 0};

  Serial.print(command_line_input);
  Serial.print("< Ascii int code, Ascii rep > ");
  Serial.print((char)command_line_input);
  Serial.println();

  if (command_line_input == 10) {
    Serial.println("Enter has entered the chat!");
  } else if (command_line_input == 33) {
    Serial.println("I am going to try and dump everything that is in the current buffer that we are keeping track of!");

    for (size_t i = 0; i < command_input.array_size; i++) {
      Serial.print((char)command_input.command_line_input[i]);

      if (command_input.command_line_input[i] == 32) {
        Serial.print("Space found at spot: ");
        Serial.println(i);
      }
      // TODO: we should grab another counter for what actual arg is there
      // arg0 is the command, arg1 is arg0 etc etc
    }

    Serial.println();
    Serial.println("These are the args found in the buffer!");
    command_input.array_size = 0; // Reset the buffer so that the user can again type something new and overrite what was in the buffer

  } else if (command_line_input == 63) {
    Serial.println((uint8_t)command_input.array_size);
  } else if (command_line_input == 8) {
    if (command_input.array_size != 0) {
      command_input.array_size -= 1;
    }
  } else {
    if ((command_line_input >= 97 && command_line_input <= 122) || command_line_input == 32) {
      Serial.println("This is a lowercase normal character we need to add to the array!");
      if (command_input.array_size < MAX_COMMAND_INPUT_LENGTH) { // This is here for guarding the character buffer because there is no reason to input more then 128 characters
        command_input.command_line_input[command_input.array_size] = command_line_input;
        command_input.array_size += 1;
      }
    }
  }

  // In this function I need to grab the characters that are parsed into this function
  // When a newline is passed the command is perceived as done and therefore we are going to execute

} // Check if this is not better as a singleton class...

struct File {
  char* name; // This is 12 chars max including the null terminator, but it therefore needs to be dynamic
  uint8_t* name_size;
  byte* file_contents; // How many bytes could each file be? Idk. Contents of files are just a big array of bytes (idk max tho)
  size_t* file_size; // Maybe this gives the additional needed information for files to actually work
}; // This is a struct of how each file is formed and this will be in the file alloc table and this is how you interface with files

class FileSystem {
  public:
    void create_file(char* file_name, byte* contents); // Creates a file in the alloc table
    byte* get_file(char* file_name); // Need to change return type eventually
    void remove_file(char* file_name); // Need to change return type eventually
    uint16_t* get_available_storage(); // Calculates the amount of unset bytes in the filesystem and returns the size in BYTES
  private:
    static File file_alloc_table[10]; // There could only be 10 files max and therefore this is an array of 10 items
}; // Is probably going to be a singleton 

// Variables that should be implemented
// CHAR (1 byte)
// INT (2 bytes)
// FLOAT (4 bytes)
// STRING (null-terminated variable size)

enum DATA_TYPE{CHAR, INT, FLOAT, STRING};

struct CHAR {
  char* data;
};

struct INT {
  int16_t* data;
};

struct FLOAT {
  float* data;
};

struct STRING {
  char* data; // Could be variable amount of string size
};

struct VariableInformation { // This is what gets stored in the actual memory table
  char* name; // Variable name
  void* type; // Variable type
  uint8_t* pid; // Process ID of the managing process
  uint8_t* memory_offset; // Offset in memory where the variable lives
  uint8_t* size; // The size in bytes of the variable
};

// The implementation of the variables is something to think about, because the VariableInformation struct holds all the information BESIDES the actual data
// and when the user wants to initialize a variable I need to enforce the max data width of the selected type to protect the system of buffer overflows.
// Mhmmm, this requires coffee

class MemoryManagementUnit {
  public:
    void store_variable(); // Takes the variable from stack to memory
    void get_variable(); // Takes the variable from memory to stack, might need to do some templating here i guess
    void mutate_variable(); // Mutates the variable in place, this also needs to be templated 
    void delete_variable(); // Deletes variable from memory
  private:
    static byte memory_table[256]; // This datatype will probably also change, even tho this should be a singleton static enforces that you will always operate on the same mem_table
}; // This will probably become a singleton

enum PROC_STATUS{LOADED, RUNNING, PAUSED}; // These are the only statuses that are actually interested for the program
// A process will just have a state machine and the statuses are jus tthe states

struct Process {
  uint8_t* pid;
  PROC_STATUS* status;
  uint8_t* stack_pointer;
  uint16_t* program_counter;
  File* file_pointer;
  uint16_t* loop_begin_address;
  byte stack[32]; // The private stack of each process
}; // All the addresses are just integers that you store in hex notation

void all_procs_execute_instruction() {
  // This function is super vague and arbitrary so still figuring out what should be here
}

class ProcessManagementUnit { // This will go to PMU or I call it ProcessManager and it will go to procMan idk yet
  public:
    void start(Process* proc);
    void pause(Process* proc);
    void resume(Process* proc);
    void kill(Process* proc);
  private:
    static Process process_table[10]; // I thought there could max be 10 processes running at one single time 
}; // This will be a singleton class I would guess

struct Stack {
  void* stack_data;
}; // Either this struct or class are not really needed I feel like

class StackManagementUnit {
  public:
    void push();
    void pop(); // Pop and push should be templated to be generic to pop and push the 4 data types no problem
    float pop_numeric(); // The doc suggests to add this but idk if I also think this is a good addition because templates are here to avoid this exact problem
  private:
    void* stack;
};

void setup(void) {
  Serial.begin(115200);
}

void loop(void) {
  // Setup loop for operating system
  while (Serial.available()) {
    // command_line_execution(Serial.readString());
    command_line_execution(Serial.read());
  }
}