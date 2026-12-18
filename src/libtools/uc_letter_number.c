typedef struct UDEntry {
    unsigned int first;
    int w4, w8;
    unsigned int flags;
} UDEntry;

typedef struct UDTab {
    int n;
    UDEntry *tab;
} UDTab;

extern UDEntry *ud_find(UDTab *t, unsigned int code) __asm__("FUN_00022690");

int UC_LetterNumberOther(UDTab *ud, unsigned int code, int *out)
{
    UDEntry *e;
    int v;

    if (ud == 0 || out == 0)
        return 0x501;
    e = ud_find(ud, code);
    if (e == 0)
        v = 2;
    else if (e->flags & 128)
        v = 0;
    else
        v = (e->flags & 64) ? 1 : 2;
    *out = v;
    return 0;
}
