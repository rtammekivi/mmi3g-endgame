/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

enum EXacDatabase {
    XAC_DATABASE_GROUP = 0xc0000000,
    XAC_DATABASE_KIND = 0xf0000000,
    XAC_EUROPE = 0x40000000,
    XAC_AMERICA = 0x80000000,
    XAC_ASIA = 0x90000000
};

int isEuropeanKind0(unsigned database, int kind) __asm__("FUN_08edd338");
int isEuropeanKind3Or12(unsigned database, int kind) __asm__("FUN_08edd280");
int isWesternKind12(unsigned database, int kind) __asm__("FUN_08edd23c");
int isOverseasKind10Or13(unsigned database, int kind) __asm__("FUN_08edd2b8");
int isOverseasKind11(unsigned database, int kind) __asm__("FUN_08edd300");
int isOverseasExitKind11(unsigned database, int kind) __asm__("FUN_08edd360");

int isWesternKind12(unsigned database, int kind)
{
    int found = 0;
    if ((database & XAC_DATABASE_GROUP) == XAC_EUROPE || (database & XAC_DATABASE_KIND) == XAC_AMERICA)
        found = 1;
    return found && kind == 12;
}

int isEuropeanKind3Or12(unsigned database, int kind)
{
    return (database & XAC_DATABASE_GROUP) == XAC_EUROPE && (kind == 3 || kind == 12);
}

int isOverseasKind10Or13(unsigned database, int kind)
{
    if ((database & XAC_DATABASE_KIND) == XAC_AMERICA) {
        switch (kind) {
        case 10:
        case 13:
            return 1;
        }
    } else if ((database & XAC_DATABASE_KIND) == XAC_ASIA) {
        switch (kind) {
        case 10:
        case 13:
            return 1;
        }
    }
    return 0;
}

int isOverseasKind11(unsigned database, int kind)
{
    return ((database & XAC_DATABASE_KIND) == XAC_AMERICA || (database & XAC_DATABASE_KIND) == XAC_ASIA) & (kind == 11);
}

int isEuropeanKind0(unsigned database, int kind)
{
    return (database & XAC_DATABASE_GROUP) == XAC_EUROPE && kind == 0;
}

int isOverseasExitKind11(unsigned database, int kind)
{
    return ((database & XAC_DATABASE_KIND) == XAC_AMERICA || (database & XAC_DATABASE_KIND) == XAC_ASIA) & (kind == 11);
}
