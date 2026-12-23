#include "sse.h"

typedef struct {
    char name[32];
    int type;
    int elem;
    short count;
    char multi;
    signed char group;
} ParamEntry;

extern const ParamEntry g_params[] __asm__("d_0003b2a0");
extern const int g_pcount __asm__("d_0003b29c");
extern const char g_digits[] __asm__("d_0003b248") __attribute__((visibility("hidden")));
extern unsigned int StarRec_PAL_strlen(const char *s);
extern int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
extern unsigned int StarRec_PAL_strcspn(const char *s, const char *set);
extern int StarRec_PAL_atoi32(const char *s);

int parse_name(const char *name, int *idx, int *channel)
{
    int ret = 0;
    const int len = StarRec_PAL_strlen(name);
    const char *suffix = 0;
    int i;

    *idx = -1;
    *channel = 0;
    for (i = 0; i < g_pcount && *idx == -1; i++) {
        const int n = StarRec_PAL_strlen(g_params[i].name);

        if (len >= n && StarRec_PAL_strncmp(name, g_params[i].name, n) == 0) {
            if (len - n > 0) {
                suffix = name + n;
                if (StarRec_PAL_strcspn(suffix, g_digits) == 0)
                    *idx = i;
                else
                    suffix = 0;
            } else
                *idx = i;
        }
    }
    if (*idx == -1)
        ret = 0x10b;
    if (ret == 0) {
        const int multi = g_params[*idx].multi;

        if (suffix != 0) {
            const int c = StarRec_PAL_atoi32(suffix);

            if (multi == 0 && c != 0)
                ret = 0x10c;
            else
                *channel = c;
        } else if (multi != 0)
            *channel = -1;
    }
    return ret;
}
