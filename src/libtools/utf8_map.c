typedef struct UMRange {
    unsigned int code;
    unsigned int a;
    unsigned int b;
} UMRange;

extern int UTF8_Decode(const char **pos, unsigned int *code);
extern int UTF8_Code(unsigned int code, char **out, int *avail);
extern int UTF8_Code_Size(unsigned int code, int *size);
extern UMRange *ud_find(void *ud, unsigned int code) __asm__("FUN_00022690");

int utf8_map(void *ud, const char *s, char *out, int alt, int size, int *outlen) __asm__("FUN_000228e4");

int utf8_map(void *ud, const char *s, char *out, int alt, int size, int *outlen)
{
    unsigned int code;
    UMRange *e;
    int rc;
    unsigned int v;

    if (ud == 0 || s == 0 || (out != 0 && size-- < 1) || (out == 0 && outlen == 0))
        return 0x501;
    if (out == 0)
        *outlen = 1;
    while (*s != 0) {
        if (UTF8_Decode(&s, &code) == 0)
            return 0x583;
        e = ud_find(ud, code);
        if (e != 0 && code == e->code) {
            if (alt != 0)
                v = e->b;
            else
                v = e->a;
            if (v != 0)
                code = v;
        }
        if (out != 0)
            rc = UTF8_Code(code, &out, &size);
        else
            rc = UTF8_Code_Size(code, outlen);
        if (rc != 0)
            return rc;
    }
    if (out != 0)
        *out = 0;
    return 0;
}
