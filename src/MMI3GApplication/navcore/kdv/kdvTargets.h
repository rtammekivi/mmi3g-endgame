#ifndef KDVTARGETS_H
#define KDVTARGETS_H

#include "kdvData.h"

enum { TARGET_COUNT = 115, NAME_TARGET_COUNT = 60 };

extern const SKdvPoint s_noPoint __asm__("d_0943586c");

SKdvTarget *targetOf(int number) __asm__("FUN_08ecb500");
void touchTarget(const SKdvTarget *target) __asm__("FUN_08ecb554");
int writeReference(int number, unsigned twid) __asm__("FUN_08ecb588");
int writeTarget(int number, const SKdvTarget *target) __asm__("FUN_08ecb604");
int readTarget(int number, SKdvTarget *target) __asm__("FUN_08ecb728");
int isTargetEmpty(const SKdvTarget *target) __asm__("FUN_08ecb784");
int readReference(int number, unsigned *twid) __asm__("FUN_08ecb7bc");
void clearTarget(SKdvTarget *target) __asm__("FUN_08ecb83c");
int deleteTarget(int number) __asm__("FUN_08ecb8b0");
int addTwid(SKdvTarget *target, unsigned twid) __asm__("FUN_08ecb944");
int containsAny(int count, const unsigned *twids, int otherCount, const unsigned *others) __asm__("FUN_08ecb9fe");
unsigned nearestTwid(const SKdvTarget *target, const SKdvPoint *point) __asm__("FUN_08ecba74");
unsigned nearestTwidOf(int number, const SKdvPoint *point) __asm__("FUN_08ecbb20");
int firstArea(int number) __asm__("FUN_08ecbb80");
void readAreas(int number, SAreaList *areas) __asm__("FUN_08ecbbf0");

SKdvNameTarget *nameTargetOf(int number) __asm__("FUN_08ecbc58");
int writeNameTarget(int number, const SKdvNameTarget *target) __asm__("FUN_08ecbca8");
int readNameTarget(int number, SKdvNameTarget *target) __asm__("FUN_08ecbd6c");
int readNames(SNameList *names, int number) __asm__("FUN_08ecbdc8");
int hasNameOf(const SNameList *names, unsigned twid) __asm__("FUN_08ecbe2c");
void clearNameTarget(SKdvNameTarget *target) __asm__("FUN_08ecbe94");
int deleteNameTarget(int number) __asm__("FUN_08ecbf08");

int setScale(SKdvPoint *point) __asm__("FUN_0827c314");

#endif
