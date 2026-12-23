#ifndef KDVAREAS_H
#define KDVAREAS_H

#include "kdvData.h"

int areaOfTwid(unsigned number) __asm__("FUN_08ea44f4");
void clearAreas(SAreaList *list) __asm__("FUN_08ea8f88");
void copyAreas(SAreaList *to, const SAreaList *from) __asm__("FUN_08ea90d4");
void addArea(SAreaList *list, int area) __asm__("FUN_08ea9118");
int containsArea(const SAreaList *list, int area) __asm__("FUN_08ea9178");
int hasAreas(const SAreaList *list) __asm__("FUN_08ea92a0");

#endif
