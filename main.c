#include "fishing.h"
#include "game_state.h"
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <termios.h>
#include <unistd.h>

#define tc_clear_screen() puts("\x1B[2J"); printf("\033[%d;%dH", 0, 0);

static struct termios old_termios, new_termios;

void reset_terminal(){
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
    ;

    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
    printf("\e[?25l");
    fflush(stdout);
    atexit(reset_terminal);
}

int main(){
    configure_terminal();
    srand(time(NULL));
    tc_clear_screen();
    GameState state = init_game_state();
    Fish randFish = generate_random_fish(&state.current_location);
    attempt_catch(&state.current_pole, &randFish);
}