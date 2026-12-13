#ifndef TERMINAL_H
#define TERMINAL_H

#define TERMINAL_COLOR_RED "red"
#define TERMINAL_COLOR_GREEN "green"
#define TERMINAL_COLOR_YELLOW "yellow"
#define TERMINAL_COLOR_BLUE "blue"
#define TERMINAL_COLOR_MAGENTA "magenta"
#define TERMINAL_COLOR_CYAN "cyan"
#define TERMINAL_COLOR_WHITE "white"
#define TERMINAL_COLOR_DEFAULT "default"

#define TERMINAL_TEXT_BOLD "bold"
#define TERMINAL_TEXT_UNDERLINE "underline"
#define TERMINAL_TEXT_REVERSED "reversed"
#define TERMINAL_TEXT_DEFAULT "default"

#define TERMINAL_KEY_UP "up"
#define TERMINAL_KEY_DOWN "down"
#define TERMINAL_KEY_RIGHT "right"
#define TERMINAL_KEY_LEFT "left"

double get_terminal_width(void);

double get_terminal_height(void);

void clear_terminal(void);
void move_cursor_to_top(void);
void move_cursor_to_bottom(void);
void move_cursor_to_position(int row, int col);
void hide_cursor(void);
void show_cursor(void);
void move_cursor_to_column(int col);
void move_cursor_to_row(int row);
void set_color(char *color);
void set_background_color(char *color);
void set_text_style(char *style);
void reset_terminal(void);
static int terminal_read_key_byte(char *ch, int timeout);
char *detect_key(void);

#ifdef TERMINAL_H_IMPLEMENTATION

#define __TERMINAL_H_VERSION__ 4

#include <errno.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>


double get_terminal_width(void){
    struct winsize w;
    ioctl(0, TIOCGWINSZ, &w);
    return (double)w.ws_col;
}

double get_terminal_height(void){
    struct winsize w;
    ioctl(0, TIOCGWINSZ, &w);
    return (double)w.ws_row;
}

void clear_terminal(void){
    printf("\033[H\033[J");
}

void move_cursor_to_top(void){
    printf("\033[H");
}

void move_cursor_to_bottom(void){
    printf("\033[%d;0H", (int)get_terminal_height());
}

void move_cursor_to_position(int row, int col){
    printf("\033[%d;%dH", row, col);
}

void hide_cursor(void){
    printf("\033[?25l");
}

void show_cursor(void){
    printf("\033[?25h");
}

void move_cursor_to_column(int col){
    printf("\033[0;%dH", col);
}

void move_cursor_to_row(int row){
    printf("\033[%d;0H", row);
}

void set_color(char *color){
    if(color != NULL){
        if(strcmp(color, TERMINAL_COLOR_RED) == 0){
            printf("\033[31m");
        } else if(strcmp(color, TERMINAL_COLOR_GREEN) == 0){
            printf("\033[32m");
        } else if(strcmp(color, TERMINAL_COLOR_YELLOW) == 0){
            printf("\033[33m");
        } else if(strcmp(color, TERMINAL_COLOR_BLUE) == 0){
            printf("\033[34m");
        } else if(strcmp(color, TERMINAL_COLOR_MAGENTA) == 0){
            printf("\033[35m");
        } else if(strcmp(color, TERMINAL_COLOR_CYAN) == 0){
            printf("\033[36m");
        } else if(strcmp(color, TERMINAL_COLOR_WHITE) == 0){
            printf("\033[37m");
        } else if(strcmp(color, TERMINAL_COLOR_DEFAULT) == 0){
            printf("\033[0m");
        }
    }
}

void set_background_color(char *color){
    if(color != NULL){
        if(strcmp(color, TERMINAL_COLOR_RED) == 0){
            printf("\033[41m");
        } else if(strcmp(color, TERMINAL_COLOR_GREEN) == 0){
            printf("\033[42m");
        } else if(strcmp(color, TERMINAL_COLOR_YELLOW) == 0){
            printf("\033[43m");
        } else if(strcmp(color, TERMINAL_COLOR_BLUE) == 0){
            printf("\033[44m");
        } else if(strcmp(color, TERMINAL_COLOR_MAGENTA) == 0){
            printf("\033[45m");
        } else if(strcmp(color, TERMINAL_COLOR_CYAN) == 0){
            printf("\033[46m");
        } else if(strcmp(color, TERMINAL_COLOR_WHITE) == 0){
            printf("\033[47m");
        } else if(strcmp(color, TERMINAL_COLOR_DEFAULT) == 0){
            printf("\033[0m");
        }
    }
}

void set_text_style(char *style){
    if(style != NULL){
        if(strcmp(style, TERMINAL_TEXT_BOLD) == 0){
            printf("\033[1m");
        } else if(strcmp(style, TERMINAL_TEXT_UNDERLINE) == 0){
            printf("\033[4m");
        } else if(strcmp(style, TERMINAL_TEXT_REVERSED) == 0){
            printf("\033[7m");
        } else if(strcmp(style, TERMINAL_TEXT_DEFAULT) == 0){
            printf("\033[0m");
        }
    }
}

void reset_terminal(void){
    clear_terminal();
    move_cursor_to_top();
    show_cursor();
    set_color(TERMINAL_COLOR_DEFAULT); // Reset text color to default
    set_background_color(TERMINAL_COLOR_DEFAULT); // Reset background color to default
    set_text_style(TERMINAL_TEXT_DEFAULT); // Reset text style to default
    set_text_style(TERMINAL_TEXT_DEFAULT); // Reset text style to default
    fflush(stdout); // Ensure all terminal changes are applied immediately
}

static int terminal_read_key_byte(char *ch, int timeout){
    ssize_t count;

    if(timeout){
        int ready;
        fd_set fds;
        struct timeval wait;

        do {
            FD_ZERO(&fds);
            FD_SET(STDIN_FILENO, &fds);
            wait.tv_sec = 0;
            wait.tv_usec = 50000;
            ready = select(STDIN_FILENO + 1, &fds, NULL, NULL, &wait);
        } while(ready < 0 && errno == EINTR);
        if(ready <= 0){
            return ready;
        }
    }

    do {
        count = read(STDIN_FILENO, ch, 1);
    } while(count < 0 && errno == EINTR);
    if(count == 0){
        errno = EIO;
        return -1;
    }
    return count < 0 ? -1 : 1;
}

/* Returns a character or TERMINAL_KEY_* string, valid until the next call.
   Returns NULL on input or terminal errors. Escape sequences wait up to 50 ms
   for each following byte; unrecognized sequences are returned byte by byte. */
char *detect_key(void){
    struct termios oldt, newt;
    static char key[6];
    static char pending[2];
    static int pending_pos, pending_len;
    char sequence[2];
    int length = 0, status, saved_errno = 0;

    if(pending_pos < pending_len){
        key[0] = pending[pending_pos++];
        key[1] = '\0';
        return key;
    }

    if(tcgetattr(STDIN_FILENO, &oldt) < 0){
        return NULL;
    }
    newt = oldt;

    newt.c_lflag &= ~(ICANON | ECHO);
    newt.c_cc[VMIN] = 1;
    newt.c_cc[VTIME] = 0;
    if(tcsetattr(STDIN_FILENO, TCSANOW, &newt) < 0){
        return NULL;
    }

    status = terminal_read_key_byte(&key[0], 0);
    key[1] = '\0';
    if(status > 0 && key[0] == '\033'){
        status = terminal_read_key_byte(&sequence[0], 1);
        if(status > 0){
            length = 1;
            if(sequence[0] == '[' || sequence[0] == 'O'){
                status = terminal_read_key_byte(&sequence[1], 1);
                if(status > 0){
                    length = 2;
                    switch(sequence[1]){
                        case 'A': strcpy(key, TERMINAL_KEY_UP); break;
                        case 'B': strcpy(key, TERMINAL_KEY_DOWN); break;
                        case 'C': strcpy(key, TERMINAL_KEY_RIGHT); break;
                        case 'D': strcpy(key, TERMINAL_KEY_LEFT); break;
                    }
                    if(key[0] != '\033'){
                        length = 0;
                    }
                }
            }
        }
    }

    if(status < 0){
        saved_errno = errno;
    }
    if(tcsetattr(STDIN_FILENO, TCSANOW, &oldt) < 0){
        return NULL;
    }
    if(saved_errno){
        errno = saved_errno;
        return NULL;
    }
    memcpy(pending, sequence, (size_t)length);
    pending_pos = 0;
    pending_len = length;
    return key;
}

#endif // TERMINAL_H_IMPLEMENTATION

#endif // TERMINAL_H
