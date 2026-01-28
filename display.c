#include "fish.h"
#include <stdio.h>
#include <unistd.h>

void print_start_menu() {
    printf("     ,%%&& %%&& %%\n");
    printf("   ,%%&%%& %%&%%& %%&\n");
    printf("  %%& %%&%% &%%&%% %% &%%\n");
    printf(" %% &%%%% %%&%% &%% %%&%%&,\n");
    printf(" &%%&%% %%&%%& %%& &%%& %%\n");
    printf("%%%%& %%&%%& %%&%%&%% %%&%%%%&\n");
    printf("&%%&%% %%&%% %% %%& &%% %%%%&\n");
    printf("&& %%&%% %%&%%& %%&%% %%&%%'\n");
    printf(" '%%&%% %%&%% %%&&%%&%%%%'%%\n");
    printf("  %% %%& %%& %%&%% &%%%%\n");
    printf("    `\\%%%%.'  /`%%&'\n");
    printf("      |    |            /`-._           _\\\\/\n");
    printf("      |,   |_          /     `-._ ..--~`_\n");
    printf("      |;   |_`\\_      /  ,\\\\.~`  `-._ -  ^\n");
    printf("      |;:  |/^}__..-,@   .~`    ~    `o ~\n");
    printf("      |;:  |(____.-'     '.   ~   -    `    ~\n");
    printf("      |;:  |  \\ / `\\       //.  -    ^   ~\n");
    printf("      |;:  |\\ /' /\\_\\_        ~. _ ~   -   //-\n");
    printf(" jgs\\\\/;:   \\'--' `---`           `\\\\//-\\\\///\n\n");
    printf("Welcome to 'Gone Fishin'!\n");
    printf("1) New Game\n2) Load Game\n");
    printf("3) Quit\n");
}

void print_cast() {
    printf(" o /──┐");
    printf("/│\\/   │");
    printf("/ \\    │");
}

void print_fish(Fish *fish) {
    switch (fish->fishId) {
    case 3:
        printf(">={III>\n");
        break;
    case 2:
        printf("><(((°>\n");
        break;
    case 1:
        printf("><(((*>\n");
        break;
    default:
        printf("Not a valid fish );\n");
        break;
    }
    return;
}