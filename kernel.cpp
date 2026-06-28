typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

#define VGA_ADDRESS 0xB8000
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

uint16_t* vga_buffer  = (uint16_t*)VGA_ADDRESS;
int terminal_column = 0;
int terminal_row =0;

struct FxoxFile {
    const char* name;
    const char* content;
};

FxoxFile virtual_disk[] = {
    {"sys/terminal.exe", "CLI_ENGINE"},
    {"sys/desktop.sys","GUI_ENGINE"},
    {"sys/foxasm.bin", "FOXASM_COMPILER"},
    {"sys/foxxlang.bin", "FOXXLANG_INTERP"},
    {"user/main.fxl", "print \"Welcome to Fxox!\""}
};
const int FILE_COUNT = 5;

void print_string(const char* str,uint8_t color = 0x0F){
    for(int i = 0; str[i] != '\0'; i++){
        if (str[i] =='\n') {
            terminal_column = 0
            terminal_row++;
            continue;
        }

        const int index = terminal_row * SCREEN_WIDTH + terminal_column;
        vga_buffer[index] = (uint16_t)str[i] | (uint16_t)color<< 8;

        terminal_column++;
        if (terminal_column >= SCREEN_WIDTH) {
            terminal_column = 0;
            terminal_row++;
        }
    }
}

bool compare_stringa(const char* s1, const char* s2) {
    
}