/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
int unitSystem() __asm__("FUN_08e84e38");
int roundDistance(int distance) __asm__("FUN_082afac0");
int displayDistance(int distance, int *unit, int *value) __asm__("FUN_082afb00");

int displayDistance(int distance, int *unit, int *value)
{
    unsigned int rest;
    if (distance < 0)
        distance = 0;
    switch (unitSystem()) {
    case 1:
        *unit = 1;
        *value = roundDistance(distance);
        if (*value > 900) {
            *unit = 2;
            *value = (unsigned int)(distance * 131 + 58950) >> 17;
        }
        return 1;
    case 2:
        *unit = 4;
        *value = roundDistance((unsigned int)(distance * 35) >> 5);
        if (*value > 900) {
            *unit = 6;
            distance += 788;
            *value = (unsigned int)(distance * 163) >> 18;
            if (!*value)
                *value = 1;
        }
        return 1;
    case 3:
        *unit = 3;
        *value = roundDistance((unsigned int)(distance * 105) >> 5);
        if (*value > 900) {
            rest = (unsigned int)(distance * 163 + 32763) >> 16;
            if (rest > 3) {
                *value = (unsigned int)(distance * 163 + 131052) >> 18;
                *unit = 6;
            } else {
                *unit = 5;
                if (!rest)
                    rest = 1;
                *value = rest;
            }
        }
        return 1;
    default:
        *unit = 0;
        *value = -1;
        return 0;
    }
}
