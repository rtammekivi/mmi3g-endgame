#include <string.h>

struct CfgTokenizer {
    const void *vptr;
    char *save;
    char *end;
    char *cur;
};

int cfgStrip(struct CfgTokenizer *t, char *dst, char *src) __asm__("FUN_0806cf90");
char *cfgToken(struct CfgTokenizer *t, char *s, const char *delim, int mode) __asm__("FUN_0806d010");

int cfgStrip(struct CfgTokenizer *t, char *dst, char *src)
{
    int n = 0;
    int comment = 0;
    char c;
    if (src == 0 || dst == 0)
        return 0;
    while ((c = *src++) != 0) {
        if (c == '/') {
            c = *src++;
            if (c == '/')
                comment = 1;
            else if (!comment) {
                *dst++ = '/';
                n++;
                if (c == -1)
                    break;
                *dst++ = c;
                n++;
            }
        } else if (c == '\n' || c == '\r')
            comment = 0;
        else if (!comment) {
            *dst++ = c;
            n++;
        }
    }
    *dst = 0;
    return n;
}
