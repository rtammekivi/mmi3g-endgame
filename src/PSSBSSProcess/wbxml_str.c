/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");
unsigned char bt_os_strcmp(const char *a, const char *b) __asm__("FUN_081d5c94");

void wbxml_StrSetUInt(struct wbxml_in *s, unsigned int v) __asm__("FUN_080da144");
void wbxml_StrSetUInt(struct wbxml_in *s, unsigned int v)
{
    char *d = s->data;
    char buf[12];
    char *p = buf;

    if (v == 0) {
        *p++ = '0';
    } else {
        do {
            *p++ = v % 10 + '0';
            v /= 10;
        } while (v);
    }
    s->len = p - buf + 1;
    for (p--; p >= buf; p--)
        *d++ = *p;
    *d = 0;
}

int wbxml_StrToUInt(struct wbxml_in *s) __asm__("FUN_080da1ac");
int wbxml_StrToUInt(struct wbxml_in *s)
{
    unsigned char *p = (unsigned char *)s->data;
    unsigned short n = s->len;
    int r = 0;

    while (n-- != 0 && *p)
        r = r * 10 + *p++ - '0';
    return r;
}

unsigned char wbxml_StrCmp(struct wbxml_in *s, const char *b) __asm__("FUN_080da1f4");
unsigned char wbxml_StrCmp(struct wbxml_in *s, const char *b)
{
    return bt_os_strcmp(s->data, b);
}

char *wbxml_StrDup(struct wbxml_in *s, const char *src) __asm__("FUN_080da20c");
char *wbxml_StrDup(struct wbxml_in *s, const char *src)
{
    unsigned short n = bt_os_strlen(src) + 1;

    if ((s->data = internStarRec_PAL_malloc(n)) == 0)
        return 0;
    FUN_081d5c38(s->data, src, n);
    s->len = n;
    return s->data;
}
