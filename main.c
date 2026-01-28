#include "display.h"
#include "game_state.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

#define tc_clear_screen()                                                      \
    puts("\x1B[2J");                                                           \
    printf("\033[%d;%dH", 0, 0);

static struct termios old_termios, new_termios;

void reset_terminal() {
    printf("\e[m");
    printf("\e[?25h");
    fflush(stdout);
    tcsetattr(STDIN_FILENO, TCSANOW, &old_termios);
}

void configure_terminal() {
    tcgetattr(STDIN_FILENO, &old_termios);
    new_termios = old_termios;

    new_termios.c_lflag &= ~(ICANON | ECHO);
    new_termios.c_cc[VMIN] = 1;
    new_termios.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
    printf("\e[?25l");
    fflush(stdout);
    atexit(reset_terminal);
}

void main_menu(char *c, GameState *state) {
    tc_clear_screen();
    print_start_menu();
    fflush(stdout);
    read(STDIN_FILENO, c, 1);
    int num = *c - '0';
    switch (num) {
    case 1:
        init_game_state(state);
        break;
    case 2:
        load_game(state);
        break;
    case 3:
        exit(0);
    default:
        printf("Invalid option\n");
        sleep(1);
        main_menu(c, state);
    }
    tc_clear_screen();
}

int main() {
    char c;
    configure_terminal();
    srand(time(NULL));
    GameState state;
    main_menu(&c, &state);
    printf("%s\n", state.current_location.name);
    return 0;
}