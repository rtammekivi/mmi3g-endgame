/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strcmp=0x0804bcd4 */
#include "mmiMostOrder.h"

enum { TEXT_SIZE = 224, AREA_AMOUNT = 16 };

extern const char s_file[] __asm__("s_09a20a5c");
extern const char s_refinement[] __asm__("s_09a20b44");

int strcmp(const char *first, const char *second);
int readFirstListName(void *list, const char *text, int flags, int *name) __asm__("FUN_08f48984");
int nextListName(void *list, int (*filter)(int name)) __asm__("FUN_08ed8894");
int isStreet(int name) __asm__("FUN_08ef3034");
int isValidId(int id) __asm__("FUN_08282790");
int readFullName(int name, char *text) __asm__("FUN_08279de8");
short getAreaNumber(int area) __asm__("FUN_082827ec");

int findStreetFEs(void *list, const char *street, const char *refinement, short *areas) __asm__("FUN_09396a24");

int findStreetFEs(void *list, const char *street, const char *refinement, short *areas)
{
    char name[TEXT_SIZE];
    char text[TEXT_SIZE];
    int id;
    int i;
    for (i = 0; street[i] && i < TEXT_SIZE - 1; i++) {
        if (street[i] == '[') {
            text[i] = 0;
            refinement = &text[i + 1];
        } else if (street[i] == ']') {
            break;
        } else {
            text[i] = street[i];
        }
    }
    text[i] = 0;
    if (refinement)
        navTrace(&mostDebug, s_refinement, refinement);
    if (readFirstListName(list, text, 0, &id)) {
        navTrace(&mostWarning, s_file, 307, -1);
        return -1;
    }
    if (!isStreet(id))
        id = nextListName(list, isStreet);
    if (!isValidId(id)) {
        navTrace(&mostWarning, s_file, 312, -2);
        return -2;
    }
    if (readFullName(id, name)) {
        navTrace(&mostWarning, s_file, 314, id);
        return -3;
    }
    if (strcmp(text, name)) {
        navTrace(&mostWarning, s_file, 316, -4);
        return -4;
    }
    areas[0] = getAreaNumber(id);
    int amount = 1;
    while (amount < AREA_AMOUNT) {
        id = nextListName(list, isStreet);
        if (!isValidId(id))
            break;
        if (readFullName(id, name)) {
            navTrace(&mostWarning, s_file, 327, id);
            break;
        }
        if (strcmp(name, text))
            break;
        areas[amount] = getAreaNumber(id);
        for (i = 0; i < amount && areas[i] != areas[amount]; i++)
            ;
        if (i == amount)
            amount++;
    }
    return amount;
}
