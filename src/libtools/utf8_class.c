typedef struct UDEntry {
    int w0, w4, w8;
    unsigned int flags;
} UDEntry;

extern int UTF8_Decode(const char **pos, unsigned int *code);
extern UDEntry *ud_find(void *ud, unsigned int code) __asm__("FUN_00022690");

int UTF8_Whitespace(void *ud, const char *s, int *out)
{
    unsigned int code;
    UDEntry *e;
    int v;
    if (ud == 0 || s == 0 || out == 0)
        return 0x501;
    if (UTF8_Decode(&s, &code) == 0)
        return 0x583;
    e = ud_find(ud, code);
    v = 0;
    if (e != 0) {
        if (e->flags & 16)
            v = 1;
    }
    *out = v;
    return 0;
}

int UTF8_Number(void *ud, const char *s, int *out)
{
    unsigned int code;
    UDEntry *e;
    int v;
    if (ud == 0 || s == 0 || out == 0)
        return 0x501;
    if (UTF8_Decode(&s, &code) == 0)
        return 0x583;
    e = ud_find(ud, code);
    v = 0;
    if (e != 0) {
        if (e->flags & 64)
            v = 1;
    }
    *out = v;
    return 0;
}

int UTF8_Letter(void *ud, const char *s, int *out)
{
    unsigned int code;
    UDEntry *e;
    int v;
    if (ud == 0 || s == 0 || out == 0)
        return 0x501;
    if (UTF8_Decode(&s, &code) == 0)
        return 0x583;
    e = ud_find(ud, code);
    v = 0;
    if (e != 0) {
        if (e->flags & 128)
            v = 1;
    }
    *out = v;
    return 0;
}
