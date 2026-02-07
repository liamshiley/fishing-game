#include "display.h"
#include "fishing.h"
#include "game_state.h"
#include "inventory.h"
#include "location.h"
#include "shop.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

void game_loop(char *c, GameState *state);
void shop_screen(char *c, GameState *state);
void fishing_loop(char *c, GameState *state);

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

bool title_menu(char *c, GameState *state) {
    tc_clear_screen();
    print_start_menu();
    fflush(stdout);
    read(STDIN_FILENO, c, 1);
    int num = 0;
    if (*c == 'q') {
        num = 3;
    } else {
        num = *c - '0';
    }
    switch (num) {
    case 1: {
        FILE *check = fopen("save.txt", "r");
        if (check != NULL) {
            fclose(check);
            tc_clear_screen();
            printf("\n\tWarning: Starting a new game will overwrite your "
                   "existing save!\n");
            printf("\tAre you sure? (y/n): ");
            fflush(stdout);
            read(STDIN_FILENO, c, 1);
            if (*c != 'y' && *c != 'Y') {
                title_menu(c, state);
                return false;
            }
        }
        if (init_game_state(state) == false)
            return false;
        save_game(state);
        return true;
    } break;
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

void fishing_operation(char *c, GameState *state) {
    sleep(1);
    printf("\n\tPress anything to return: ");
    fflush(stdout);
    tcflush(STDIN_FILENO, TCIFLUSH);
    read(STDIN_FILENO, c, 1);
    tcflush(STDIN_FILENO, TCIFLUSH);
    fishing_loop(c, state);
    return;
}

void fishing_loop(char *c, GameState *state) {
    tc_clear_screen();
    printf("%s:\n", state->current_location->name);
    printf("\t1) Cast Line\n\t2) Display Rarities\n\t3/q) "
           "Quit\n\n\n\tInventory:%d/%d\n\tCurrent "
           "Pole: %s",
           state->inventory.count, state->inventory.maxCap,
           state->current_pole.name);
    fflush(stdout);
    read(STDIN_FILENO, c, 1);
    tcflush(STDIN_FILENO, TCIFLUSH);
    if (*c == 'q' || *c == '3') {
        game_loop(c, state);
        return;
    }
    int choice = *c - '0';
    switch (choice) {
    case 1:
        tc_clear_screen();
        Fish randomFish = generate_random_fish(state->current_location, state);
        if (attempt_catch(&state->current_pole, &randomFish) == true) {
            if (add_fish(&state->inventory, &randomFish) == false) {
                printf(":\n\tYour inventory is full, the %s got away...",
                       randomFish.type);
            } else {
                printf("You caught a %s! It is about %.2f LB's\n",
                       randomFish.type, randomFish.weight);
            }
            printf("\nInventory: %d/%d\n", state->inventory.count,
                   state->inventory.maxCap);
            printf("\n");
            print_fish(&randomFish);
        }
        fishing_operation(c, state);
        return;
    case 2:
        tc_clear_screen();
        print_fish_rarities(state->current_location, &state->current_pole);
        fishing_operation(c, state);
        return;
    default:
        printf("\nInvalid option\n");
        sleep(1);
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
void inventory_screen(char *c, GameState *state) {
    tc_clear_screen();
    print_inventory(state);
    printf("\n");
    printf("\t0/q) Quit\n");
    printf("\t1-%d) Inspect Fish\n", state->inventory.maxCap);
    fflush(stdout);
    tcflush(STDIN_FILENO, TCIFLUSH);
    int i = 0;
    char buffer[255];
    memset(buffer, 0, sizeof(buffer));
    *c = '\0';
    printf("\n\tSelection: ");
    while (read(STDIN_FILENO, c, 1) == 1 && *c != '\n') {
        if (i == 0 && (*c == 'q' || *c == '0')) {
            game_loop(c, state);
            return;
        }
        printf("%c", *c);
        fflush(stdout);
        buffer[i++] = *c;
        if (i >= 255) {
            break;
        }
    }
    buffer[i] = '\0';
    if (strcmp(buffer, "q") == 0 || strcmp(buffer, "0") == 0) {
        game_loop(c, state);
        return;
    }
    int choice = atoi(buffer);
    if (1 > choice || choice > state->inventory.maxCap) {
        printf("\n\tInvalid option\n");
        sleep(1);
        inventory_screen(c, state);
        return;
    }
    if (choice > state->inventory.count) {
        printf("\n\t%d: This slot is empty!\n", choice);
        sleep(1);
        inventory_screen(c, state);
        return;
    }
    tc_clear_screen();
    printf("\n\n\n");
    Fish *fish = &state->inventory.fish_array[choice - 1];
    print_fish(fish);
    printf("\n");
    printf("\n\tType: %s\n\tWeight: %.2f\n\tRarity: %d", fish->type,
           fish->weight, fish->rarity);
    fflush(stdout);
    sleep(1);
    printf("\n\n\tPress anything to return: ");
    fflush(stdout);
    tcflush(STDIN_FILENO, TCIFLUSH);
    read(STDIN_FILENO, c, 1);
    tcflush(STDIN_FILENO, TCIFLUSH);
    inventory_screen(c, state);
    return;
}

void shop_operation(char *c, GameState *state) {
    sleep(1);
    printf("\n\tPress anything to return: ");
    fflush(stdout);
    tcflush(STDIN_FILENO, TCIFLUSH);
    read(STDIN_FILENO, c, 1);
    tcflush(STDIN_FILENO, TCIFLUSH);
    shop_screen(c, state);
    return;
}

void select_fish_to_sell(char *c, GameState *state) {
    int i = 0;
    char buffer[255];
    memset(buffer, 0, sizeof(buffer));
    *c = '\0';
    tcflush(STDIN_FILENO, TCIFLUSH);
    while (read(STDIN_FILENO, c, 1) == 1 && *c != '\n') {
        printf("%c", *c);
        fflush(stdout);
        buffer[i++] = *c;
        if (i >= 255) {
            break;
        }
    }
    buffer[i] = '\0';
    int choice = atoi(buffer);

    if (1 > choice || choice > state->inventory.maxCap) {
        printf("\n\tInvalid option\n");
        sleep(1);
        shop_screen(c, state);
        return;
    }
    // We finally know that the user entered a number within the bounds of their
    // inventory, Now we need to check if there is even a slot in the inventory
    // LOL
    if (choice > state->inventory.count) {
        printf("\n\t%d: This slot is empty!\n", choice);
        sleep(1);
        shop_screen(c, state);
        return;
    }
    Fish newFish = state->inventory.fish_array[choice];
    float amount = sell_fish(state, choice - 1);
    if (amount > 0) {
        printf("\n\tYou sold a %s for %.2f!\n", newFish.type, amount);
        fflush(stdout);
    } else {
        printf("\n\tNo fish to sell!");
    }
    return;
}

void shop_screen(char *c, GameState *state) {
    tc_clear_screen();
    print_shop(state);
    fflush(stdout);
    tcflush(STDIN_FILENO, TCIFLUSH);
    read(STDIN_FILENO, c, 1);
    float amountSoldFor = 0.0;
    if (*c == 'q' || *c == '5') {
        game_loop(c, state);
        return;
    }
    int choice = *c - '0';
    switch (choice) {
    case 1:
        if (upgrade_boat(state)) {
            Location *loc = get_location(state->highestLocation);
            printf("\n\tYou upgraded your boat! You can now travel to: %s\n",
                   loc->name);
        }
        shop_operation(c, state);
        return;
    case 2:
        upgrade_pole(state);
        shop_operation(c, state);
        return;
    case 3:
        tc_clear_screen();
        print_inventory(state);
        printf("\n\tSelect Fish to Sell: ");
        fflush(stdout);
        select_fish_to_sell(c, state);
        shop_operation(c, state);
        return;
    case 4:
        amountSoldFor = sell_all(state);
        if (amountSoldFor > 0.0) {
            printf("\n\tYou sold all your fish for: %.2f", amountSoldFor);
        } else {
            printf("\n\tYou got no fish to sell! Keep fishing pal!\n");
        }
        shop_operation(c, state);
        return;
    default:
        printf("\n\tInvalid Input");
        fflush(stdout);
        sleep(1);
        shop_screen(c, state);
        return;
    }
}

void game_loop(char *c, GameState *state) {
    tc_clear_screen();
    tcflush(STDIN_FILENO, TCIFLUSH);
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
        shop_screen(c, state);
        break;
    case 3:
        inventory_screen(c, state);
        break;
    case 4:
        free_inventory(&state->inventory);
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