#ifndef CENUMNAME_H
#define CENUMNAME_H

class CHBString;

struct CEnumName {
    int value;
    const char *name;
};

const char *enumName(const CEnumName *table, int value) __asm__("FUN_087f4124");
int enumValue(const CEnumName *table, const CHBString &name) __asm__("FUN_087f419c");

#endif
