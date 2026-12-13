#include <stdbool.h>
#include "display.h"

void main(void)
{
    dinit();
    dclear(C_WHITE);

    drect(10, 10, 69, 69, C_RED);
    drect(90, 10, 149, 69, C_GREEN);
    drect(170, 10, 229, 69, C_BLUE);

    drect(0, 30, 239, 49, C_INVERT);

    while (true)
    {
        ;
    }
}
