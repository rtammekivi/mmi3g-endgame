#ifndef OPTIONS_H
#define OPTIONS_H

typedef struct options {
    unsigned level;
    unsigned channels;
    unsigned priority;
    char name[50];
    unsigned char print;
    unsigned instance;
    unsigned char protocol;
} options_t;

typedef struct hal_options {
    unsigned vendorId;
    unsigned deviceId;
    unsigned offset;
    unsigned bar;
    int intr;
} hal_options_t;

void optionsInit(void) __asm__("FUN_080440e0");
options_t *optionsGet(void) __asm__("FUN_08044140");
hal_options_t *halOptionsGet(void) __asm__("FUN_08044160");
void optionsParse(int argc, char **argv) __asm__("FUN_08044180");
void optionsPrint(void) __asm__("FUN_08044480");

#endif
