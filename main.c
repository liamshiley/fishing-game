#include "display.h"
#include "fishing.h"
#include "game_state.h"
#include "inventory.h"
#include "location.h"
#include <stdbool.h>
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

void game_loop(char *c, GameState *state);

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

bool title_menu(char *c, GameState *state) {
    tc_clear_screen();
    print_start_menu();
    fflush(stdout);
    read(STDIN_FILENO, c, 1);
    int num = *c - '0';
    switch (num) {
    case 1:
        if (init_game_state(state) == false)
            return false;
        save_game(state);
        return true;
        break;
    case 2:
        if (load_game(state) == false) {
            printf("Invalid, no saved game");
            fflush(stdout);
            sleep(1);
            title_menu(c, state);
        }
        save_game(state);
        return true;
        break;
    case 3:
        exit(0);
    default:
        printf("Invalid option\n");
        sleep(1);
        title_menu(c, state);
    }
    tc_clear_screen();
    return true;
}

int main_menu(char *c) {
    tc_clear_screen();
    print_main_menu();
    fflush(stdout);
    read(STDIN_FILENO, c, 1);
    int num = *c - '0';
    return num;
}

void fishing_loop(char *c, GameState *state) {
    tc_clear_screen();
    printf("\t1) Cast Line\n\t2) Quit\n");
    fflush(stdout);
    read(STDIN_FILENO, c, 1);
    if (*c == 'q') {
        game_loop(c, state);
        return;
    }
    int choice = *c - '0';
    Fish randomFish;
    if (choice == 1) {
        randomFish = generate_random_fish(state->current_location);
    }
    switch (choice) {
    case 1:
        print_cast();
        if (attempt_catch(&state->current_pole, &randomFish) == true) {
            add_fish(&state->inventory, &randomFish);
            printf("\n\tInventory: %d/%d\n", state->inventory.count,
                   state->inventory.maxCap);
            print_fish(&randomFish);
            sleep(1);
            tcflush(STDIN_FILENO, TCIFLUSH);
            printf("\nPress anything to return: ");
            getchar();
            tcflush(STDIN_FILENO, TCIFLUSH);
            fishing_loop(c, state);
        } else {
            fishing_loop(c, state);
            return;
        }
        break;
    case 2:
        game_loop(c, state);
        return;
    default:
        printf("Invalid option\n");
        sleep(1);
        tcflush(STDIN_FILENO, TCIFLUSH);
        fishing_loop(c, state);
        return;
    }
}

void choose_location(char *c, GameState *state) {
    tc_clear_screen();
    print_location_list(state);
    fflush(stdout);

    read(STDIN_FILENO, c, 1);
    if (*c == 'q') {
        game_loop(c, state);
        return;
    }
    int choice = *c - '0';
    if (state->unlocked_locations[choice - 1] == true) {
        Location *loc = get_location(choice);
        if (loc == NULL) {
            printf("Invalid location");
            sleep(1);
            tcflush(STDIN_FILENO, TCIFLUSH);

            choose_location(c, state);
            return;
        }
        state->current_location = loc;
        tc_clear_screen();
        printf("Traveling to the %s\n", state->current_location->name);
        fflush(stdout);
        sleep(1);
        tcflush(STDIN_FILENO, TCIFLUSH);
        fishing_loop(c, state);
        return;
    } else {
        tcflush(STDIN_FILENO, TCIFLUSH);
        printf("You have not unlocked this location yet!\n");
        sleep(1);
        tcflush(STDIN_FILENO, TCIFLUSH);
        choose_location(c, state);
    }
}

void game_loop(char *c, GameState *state) {
    tc_clear_screen();
    int menuChoice = main_menu(c);
    if (*c == 'q') {
        save_game(state);
        exit(0);
    }
    switch (menuChoice) {
    case 1:
        choose_location(c, state);
        break;
    case 2:

    case 3:

    case 4:
        save_game(state);
        exit(0);
    default:
        printf("Invalid option");
        game_loop(c, state);
        return;
    }
}

int main() {
    char c;
    configure_terminal();
    srand(time(NULL));
    GameState state;
    title_menu(&c, &state);
    game_loop(&c, &state);
    return 0;
}