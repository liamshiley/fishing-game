#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(){
    srand(time(NULL));
    time_t timer;
    timer = time(&timer);
    time_t timerTwo;
    getchar();
    timerTwo = time(&timerTwo);
    double seconds = (double) timerTwo - (double) timer;
    printf("%f\n", (double) seconds);

}