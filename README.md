# terminal.h

A C library for changing terminal settings and detecting key presses.

## Installation

To install `terminal.h`, run the following command:

```sh
chmod +x install
./install
```

alternatively, you can manually copy `src/terminal.h` to `/usr/local/include/sourceguy/terminal.h`.

## Usage

Include the header in your C source files:

```c
#define TERMINAL_H_IMPLEMENTATION

#include <sourceguy/terminal.h>

int main(){
    clear_terminal();
    move_cursor_to_top();
    set_text_style(TERMINAL_TEXT_BOLD); // Set text style to bold
    while(1){
        char *key = detect_key();
        if(key == NULL){
            perror("detect_key");
            return 1;
        }
        if(*key == 'q'){
            break;
        }
        printf("You pressed: %s\n", key);
    }
    return 0;
}
```