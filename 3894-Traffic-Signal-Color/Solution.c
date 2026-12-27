#include <stdlib.h>
#include <string.h>

char* trafficSignal(int timer) {
    const char* color;

    if (timer == 0)
        color = "Green";
    else if (timer == 30)
        color = "Orange";
    else if (timer > 30 && timer <= 90)
        color = "Red";
    else
        color = "Invalid";

    char* result = malloc(strlen(color) + 1);

    if (result != NULL)
        strcpy(result, color);

    return result;
}
