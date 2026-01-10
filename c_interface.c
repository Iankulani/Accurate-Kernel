#include <stdint.h>

// Function pointer type for C functions
typedef void (*c_function_ptr)(void);

// Function pointer type for C++ functions
typedef void (*cpp_function_ptr)(void);

// Registry of C functions
typedef struct {
    const char* name;
    c_function_ptr func;
} c_function_entry;

// Registry of C++ functions
typedef struct {
    const char* name;
    cpp_function_ptr func;
} cpp_function_entry;

// Maximum number of registered functions
#define MAX_C_FUNCTIONS 100
#define MAX_CPP_FUNCTIONS 100

static c_function_entry c_functions[MAX_C_FUNCTIONS];
static cpp_function_entry cpp_functions[MAX_CPP_FUNCTIONS];
static int c_func_count = 0;
static int cpp_func_count = 0;

// Register a C function
int register_c_function(const char* name, c_function_ptr func) {
    if (c_func_count >= MAX_C_FUNCTIONS) return -1;
    
    c_functions[c_func_count].name = name;
    c_functions[c_func_count].func = func;
    c_func_count++;
    
    return 0;
}

// Register a C++ function
int register_cpp_function(const char* name, cpp_function_ptr func) {
    if (cpp_func_count >= MAX_CPP_FUNCTIONS) return -1;
    
    cpp_functions[cpp_func_count].name = name;
    cpp_func_count++;
    
    return 0;
}

// Invoke a C function by name
int invoke_c_function(const char* name) {
    for (int i = 0; i < c_func_count; i++) {
        if (strcmp(c_functions[i].name, name) == 0) {
            c_functions[i].func();
            return 0;
        }
    }
    return -1; // Function not found
}

// Invoke a C++ function by name
int invoke_cpp_function(const char* name) {
    for (int i = 0; i < cpp_func_count; i++) {
        if (strcmp(cpp_functions[i].name, name) == 0) {
            cpp_functions[i].func();
            return 0;
        }
    }
    return -1; // Function not found
}

// Example C function
void example_c_function() {
    // This function can be called from kernel
    // or from Telegram commands
}

// Initialize C interface
void init_c_interface() {
    // Register example functions
    register_c_function("example", example_c_function);
    register_c_function("reboot", reboot_system);
    register_c_function("shutdown", shutdown_system);
}