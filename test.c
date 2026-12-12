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
            reset_terminal(); // Reset terminal settings before exiting
            break;
        }
        printf("You pressed: %s\n", key);
    }
    reset_terminal(); // Reset terminal settings before exiting
    return 0;
}