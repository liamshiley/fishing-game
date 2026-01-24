#include "fishing.h"
#include "location.h"
#include "pole.h"
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>
#include <termios.h>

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
    Pole pole = create_starting_pole();
    Location location = create_starter_pond();
    Fish randFish = generate_random_fish(&location);
    attempt_catch(&pole, &randFish);
    // char c;
    // struct timeval start, end;
    // gettimeofday(&start, NULL);
    // read(STDIN_FILENO, &c, 1);
    // gettimeofday(&end, NULL);
    // double seconds = (end.tv_sec - start.tv_sec) + 
    // (end.tv_usec  - start.tv_usec) / 1000000.0;
    // printf("%.3f\n", (double) seconds);
}