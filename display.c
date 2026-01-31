#include "display.h"
#include "fish.h"
#include "game_state.h"
#include "location.h"
#include <stdio.h>
#include <unistd.h>

void print_location_list(GameState *state) {
    printf("                               __  __\n");
    printf("                              |  \\/  | __ _ _ __\n");
    printf("                              | |\\/| |/ _` | '_ \\\n");
    printf("                              | |  | | (_| | |_) |\n");
    printf("                              |_|  |_|\\__,_| .__/\n");
    printf("                                           |_|\n\n");

    for (int i = 1; i <= 10; i++) {
        if (state->unlocked_locations[i - 1] == true) {
            Location *loc = get_location(i);
            if (loc != NULL) {
                printf("\t%d) %s\n", i, loc->name);
            } else {
                printf("\t%d) Unknown\n", i);
            }
        } else {
            printf("\t%d) Locked\n", i);
        }
    }
    printf("\t\n\nClick q to go back\n");
}

void print_main_menu() {
    printf("         ____  ___  _   _ _____   _____ ___ ____  _   _ ___ _  "
           " _  ____\n");
    printf("        / ___|/ _ \\| \\ | | ____| |  ___|_ _/ ___|| | | |_ _| \\ "
           "| |/ ___|\n");
    printf("       | |  _| | | |  \\| |  _|   | |_   | |\\___ \\| |_| || ||  "
           "\\| | |  _\n");
    printf("       | |_| | |_| | |\\  | |___  |  _|  | | ___) |  _  || || |\\  "
           "| |_| |\n");
    printf("        \\____|\\___/|_| \\_|_____| |_|   |___|____/|_| |_|___|_| "
           "\\_|\\____|\n");
    fflush(STDIN_FILENO);
    printf("\n");
    printf("\t1) Go Fishing\n");
    printf("\t2) Shop\n");
    printf("\t3) Inventory\n");
    printf("\t4/q) Quit");
}

void print_start_menu() {
    printf("\t     ,%%&& %%&& %%\n");
    printf("\t   ,%%&%%& %%&%%& %%&\n");
    printf("\t  %%& %%&%% &%%&%% %% &%%\n");
    printf("\t %% &%%%% %%&%% &%% %%&%%&,\n");
    printf("\t &%%&%% %%&%%& %%& &%%& %%\n");
    printf("\t%%%%& %%&%%& %%&%%&%% %%&%%%%&\n");
    printf("\t&%%&%% %%&%% %% %%& &%% %%%%&\n");
    printf("\t&& %%&%% %%&%%& %%&%% %%&%%'\n");
    printf("\t '%%&%% %%&%% %%&&%%&%%%%'%%\n");
    printf("\t  %% %%& %%& %%&%% &%%%%\n");
    printf("\t    `\\%%%%.'  /`%%&'\n");
    printf("\t      |    |            /`-._           _\\\\/\n");
    printf("\t      |,   |_          /     `-._ ..--~`_\n");
    printf("\t      |;   |_`\\_      /  ,\\\\.~`  `-._ -  ^\n");
    printf("\t      |;:  |/^}__..-,@   .~`    ~    `o ~\n");
    printf("\t      |;:  |(____.-'     '.   ~   -    `    ~\n");
    printf("\t      |;:  |  \\ / `\\       //.  -    ^   ~\n");
    printf("\t      |;:  |\\ /' /\\_\\_        ~. _ ~   -   //-\n");
    printf("\t jgs\\\\/;:   \\'--' `---`           `\\\\//-\\\\///\n\n");
    printf("\tWelcome to 'Gone Fishin'!\n");
    printf("\t1) New Game\n\t2) Load Game\n");
    printf("\t3) Quit\n");
}

void print_cast() {
    printf(" o /──┐\n");
    printf("/│\\/   │\n");
    printf("/ \\    │\n");
}

void print_fish(Fish *fish) {
    switch (fish->fishId) {
    case 3:
        printf("\t>={III>\n");
        break;
    case 2:
        printf("\t><(((°>\n");
        break;
    case 1:
        printf("\t><(((*>\n");
        break;
    default:
        printf("Not a valid fish );\n");
        break;
    }
    return;
}