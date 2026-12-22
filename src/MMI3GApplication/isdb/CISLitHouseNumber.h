#ifndef CISLITHOUSENUMBER_H
#define CISLITHOUSENUMBER_H

enum LitHouseNumberType {
    LitHouseNumberSingle,
    LitHouseNumberEven,
    LitHouseNumberOdd,
    LitHouseNumberAll
};

enum LitDirection {
    LitDirectionNone,
    LitDirectionNorth,
    LitDirectionSouth,
    LitDirectionEast,
    LitDirectionWest,
    LitDirectionNorthEast,
    LitDirectionSouthEast,
    LitDirectionNorthWest,
    LitDirectionSouthWest,
    LitDirectionUnknown = 15
};

int parseLitDirection(const char *text) __asm__("FUN_08ccf2ec");
int overlapsHouseNumbers(int first, int last, unsigned type, int low, int high) __asm__("FUN_08ccf3a0");
int containsHouseNumber(int number, unsigned type, int low, int high) __asm__("FUN_08ccf41c");
void collectNextCharacters(int number, const char *text, unsigned type, int low, int high, const char *suffix, int *characters) __asm__("FUN_08ccf484");
int isHouseNumberPrefix(int number, unsigned type, int low, int high) __asm__("FUN_08ccf5ec");

#endif
