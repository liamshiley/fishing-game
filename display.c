#include "display.h"
#include "game_state.h"
#include "inventory.h"
#include "location.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

void print_location_list(GameState *state) {
    printf("                               __  __\n");
    printf("                              |  \\/  | __ _ _ __\n");
    printf("                              | |\\/| |/ _` | '_ \\\n");
    printf("                              | |  | | (_| | |_) |\n");
    printf("                              |_|  |_|\\__,_| .__/\n");
    printf("                                           |_|\n\n");

    for (int i = 1; i <= LOCATION_AMOUNT; i++) {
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

void print_inventory(GameState *state) {
    if (state->inventory.count < 10) {
        printf("---------------\n");
        for (int i = 0; i < state->inventory.count; i++) {
            printf("|");
            printf("|");
            print_fish(&state->inventory.fish_array[i]);
            printf("|%s", state->inventory.fish_array[i].type);
        }
    } else {
        int rows =
            (state->inventory.count <= 10 ? 1
                                          : 1 + state->inventory.count / 10);
    }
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
    // Location 1
    if (strcmp(fish->type, "Bluegill")) {
        printf("\t  /\\ \n");
        printf("\t ><((°>\n");
        printf("\t  \\/ \n");
    } else if (strcmp(fish->type, "Largemouth Bass")) {
        printf("   /\\\n");
        printf(" >-(((((__°>\n");
        printf("   \\/\n");
    } else if (strcmp(fish->type, "Koi")) {
        printf("   /\\\n");
        printf(" }<))))°>\n");
        printf("   \\/\n");
    } else if (strcmp(fish->type, "Mirror Carp")) {
        printf("    /\\\n");
        printf(" >*(((((**°>\n");
        printf("    \\/\n");
    }

    // Location 2
    else if (strcmp(fish->type, "Catfish")) {
        printf("  /\\\n");
        printf(" ><{{{°>\n");
        printf("  \\/\n");
    } else if (strcmp(fish->type, "Eel")) {
        printf(" ~~~~~~°>\n");
    } else if (strcmp(fish->type, "Giant Catfish")) {
        printf("    /\\\n");
        printf(" >--(((((((__°>\n");
        printf("    \\/\n");
    } else if (strcmp(fish->type, "Alligator")) {
        printf("        /\\\n");
        printf(" °<_____((((((((>--\n");
        printf("        \\/\n");
    }

    // Location 3
    else if (strcmp(fish->type, "Trout")) {
        printf("  /\\\n");
        printf(" ><(((°>\n");
        printf("  \\/\n");
    } else if (strcmp(fish->type, "Smallmouth Bass")) {
        printf("   /\\\n");
        printf(" >D(((__°>\n");
        printf("   \\/\n");
    } else if (strcmp(fish->type, "Walleye")) {
        printf("  /\\/\\\n");
        printf(" ><(((((°>\n");
        printf("  \\/\n");
    } else if (strcmp(fish->type, "Sturgeon")) {
        printf("    /\\\n");
        printf(" >===(((((__°>\n");
        printf("    \\/\n");
    } else if (strcmp(fish->type, "Bull Shark")) {
        printf("      /\\\n");
        printf(" >-[((((/((°>\n");
        printf("      \\/\n");
    }

    // Location 4
    else if (strcmp(fish->type, "Perch")) {
        printf("  /\\\n");
        printf(" ><(°>\n");
        printf("  \\/\n");
    } else if (strcmp(fish->type, "Bluegill")) {
        printf("  /\\\n");
        printf(" )(((°>\n");
        printf("  \\/\n");
    } else if (strcmp(fish->type, "Lake Trout")) {
        printf("   /\\\n");
        printf(" >-|(((((__°>\n");
        printf("   \\/\n");
    } else if (strcmp(fish->type, "Alligator Gar")) {
        printf("    /\\\n");
        printf(" >==D(((((((__°>\n");
        printf("    \\/\n");
    } else if (strcmp(fish->type, "Greenland Shark")) {
        printf("        /\\\n");
        printf(" >--[(((((/(((((__°>\n");
        printf("        \\/\n");
    }

    // Location 5
    else if (strcmp(fish->type, "Brook Trout")) {
        printf("  /\\\n");
        printf(" ><·(°>\n");
        printf("  \\/\n");
    } else if (strcmp(fish->type, "Rainbow Trout")) {
        printf("   \033[31m/\\\033[0m\n");
        printf(" \033[31m>\033[33m<\033[32m(\033[34m(\033[35m(\033[36m°\033["
               "31m>\033[0m\n");
        printf("   \033[33m\\/\033[0m\n");
    } else if (strcmp(fish->type, "Chinook Salmon")) {
        printf("   /\\\n");
        printf(" >-(((((__°>\n");
        printf("   \\/\n");
    } else if (strcmp(fish->type, "Bull Trout")) {
        printf("    /\\\n");
        printf(" >-·(((((__°>\n");
        printf("    \\/\n");
    } else if (strcmp(fish->type, "Beluga Sturgeon")) {
        printf("     /\\\n");
        printf(" >===(((((((((__°>\n");
        printf("     \\/\n");
    } else if (strcmp(fish->type, "White Sturgeon")) {
        printf("      \033[97m/\\\033[0m\n");
        printf(" \033[97m>===(((((((((((((__°>\033[0m\n");
        printf("      \033[97m\\/\033[0m\n");
    } else if (strcmp(fish->type, "Oarfish")) {
        printf("  \033[34m/\\\033[0m\n");
        printf(" \033[34m>~~~~~~~~~~~~~~~~~~~~~~°>\033[0m\n");
        printf("  \033[34m\\/\033[0m\n");
    }
    return;
}
