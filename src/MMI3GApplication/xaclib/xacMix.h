#ifndef XACMIX_H
#define XACMIX_H

#include "xacTrace.h"

#define XAC_NO_NAME 0x3ffff
#define XAC_MIX_ENTRIES 16

typedef struct {
    short m_number;
    short m_pad2;
    int m_range[2];
    unsigned m_area;
    unsigned m_name;
    char m_text[224];
} SXacMixEntry;

typedef struct {
    SXacMixEntry m_entries[XAC_MIX_ENTRIES];
    short m_current;
    short m_count;
    short m_isFirst;
    short m_pad3910;
    unsigned m_center;
} SXacMix;

typedef struct {
    short m_count;
    short m_pad2;
    unsigned m_area;
    char m_pad8[2952 - 8];
    short m_numbers[XAC_MIX_ENTRIES];
} SXacMixPath;

extern const char s_mixSource[] __asm__("s_09929998");
#define XAC_SOURCE_FILE s_mixSource

int xacIsNameId(unsigned name) __asm__("FUN_08282790");
int xacGetNumber(unsigned name) __asm__("FUN_082827ec");
unsigned xacNameId(unsigned type, int number, int part) __asm__("FUN_082828dc");
int xacNameText(unsigned name, char *text) __asm__("FUN_08279de8");
int xacGetNameType(unsigned name, int *type) __asm__("FUN_0827a0f0");
int xacCompareNames(const char *a, const char *b) __asm__("FUN_08277cd4");
int xacFindNamePath(SXacMixPath *path, int number, unsigned *name) __asm__("FUN_0827ac20");

int xacInitMix(SXacMix *mix) __asm__("FUN_08f47e8c");
int xacAddMixNumber(SXacMix *mix, int number) __asm__("FUN_08f47efc");
int xacAddMixName(SXacMix *mix, unsigned name) __asm__("FUN_08f47f48");
int xacSetMixPath(SXacMix *mix, SXacMixPath *path) __asm__("FUN_08f47fc8");
int xacSetMixNumbers(SXacMix *mix, const short *numbers, int count) __asm__("FUN_08f480b0");
int xacSetMixNames(SXacMix *mix, const unsigned *names, int count) __asm__("FUN_08f48144");
int xacGetMixNames(SXacMix *mix, unsigned *names, short *count) __asm__("FUN_08f48220");
unsigned xacGetMixName(SXacMix *mix) __asm__("FUN_08f48300");
char *xacGetMixText(SXacMix *mix) __asm__("FUN_08f48344");
int xacSelectMixEntry(SXacMix *mix, int isForward) __asm__("FUN_08f48384");
int xacFirstMixName(SXacMix *mix, unsigned *name) __asm__("FUN_08f48830");
int xacPreviousMixName(SXacMix *mix, unsigned *name) __asm__("FUN_08f48c0c");
int xacNextMixName(SXacMix *mix, unsigned *name) __asm__("FUN_08f48490");
int xacSearchMix(SXacMix *mix, const char *text, int limit, unsigned *name) __asm__("FUN_08f48984");
int xacFindMixName(SXacMix *mix, unsigned name) __asm__("FUN_08f48b44");

#endif
