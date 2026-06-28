// Strictly freestanding definitions since standard headers do not exist here
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

#define VGA_ADDRESS 0xB8000
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

uint16_t* vga_buffer = (uint16_t*)VGA_ADDRESS;
int terminal_column = 0;
int terminal_row = 0;

// Hardcoded System File Structures
struct FxoxFile {
    const char* name;
    const char* content;
};

FxoxFile virtual_disk[] = {
    {"sys/terminal.exe", "CLI_ENGINE"},
    {"sys/desktop.sys",  "GUI_ENGINE"},
    {"sys/foxasm.bin",   "FOXASM_COMPILER"},
    {"sys/foxxlang.bin", "FOXXLANG_INTERP"},
    {"user/main.fxl",    "print \"Welcome to Fxox!\""}
};
const int FILE_COUNT = 5;

// Basic terminal string output helper
void print_string(const char* str, uint8_t color = 0x0F) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            terminal_column = 0;
            terminal_row++;
            continue;
        }
        
        const int index = terminal_row * SCREEN_WIDTH + terminal_column;
        vga_buffer[index] = (uint16_t)str[i] | (uint16_t)color << 8;
        
        terminal_column++;
        if (terminal_column >= SCREEN_WIDTH) {
            terminal_column = 0;
            terminal_row++;
        }
    }
}

// Custom strcmp to verify text commands without standard libraries
bool compare_string(const char* s1, const char* s2) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) return false;
        i++;
    }
    return s1[i] == s2[i];
}

// Real Fxox Kernel Initialization
extern "C" void kernel_main() {
    // Clear screen natively (write blank spaces to entire video memory range)
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        vga_buffer[i] = (uint16_t)' ' | (uint16_t)0x07 << 8;
    }

    print_string("Initializing Fxox Architecture...\n", 0x0A); // Green Text
    print_string("VFS Mounted successfully.\n\n", 0x0F);

    // List the system storage files registered at boot
    print_string("Available Files:\n", 0x0E);
    for(int i = 0; i < FILE_COUNT; i++) {
        print_string(" -> ");
        print_string(virtual_disk[i].name);
        print_string("\n");
    }

    print_string("\nFxox Kernel active. Ready for input.\n$ ", 0x0B);
}
