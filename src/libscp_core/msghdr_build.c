#include "scp.h"

typedef struct HdrBuf {
    int a0;
    int a4;
    int a8;
    char *buf;
    int pos;
} HdrBuf;

int StarRec_PAL_sprintf(char *out, const char *fmt, ...);
int StarRec_PAL_strncpy(char *dst, const char *src, int n);
int StarRec_PAL_getCurrentTime(void);

int FUN_0001ef68(HdrBuf *p, const char *a, int unused, const char *v1, const char *n1, const char *v2,
                 const char *n2, int flag)
{
    int ret = 0;

    if (p == NULL || p->buf == NULL || a == NULL) {
        ret = 2;
    } else if (StarRec_PAL_sprintf(p->buf, "<     %06d") < 0 || StarRec_PAL_strncpy(p->buf + 1, a, 4) == 0) {
        ret = 3;
    } else {
        p->pos = 13;
        if (flag != 0) {
            if (StarRec_PAL_sprintf(p->buf + 12, " TS_10_%010d", StarRec_PAL_getCurrentTime()) < 0) {
                ret = 3;
            } else {
                p->pos = p->pos + 17;
            }
        }
        if (ret == 0 && v1 != NULL) {
            if (StarRec_PAL_sprintf(p->buf + p->pos - 1, "   _%02d_%s", StarRec_PAL_strlen(n1), n1) < 0 ||
                StarRec_PAL_strncpy(p->buf + p->pos, v1, 2) == 0) {
                ret = 3;
            } else {
                p->pos = p->pos + StarRec_PAL_strlen(n1) + 7;
            }
        }
        if (ret == 0 && v2 != NULL) {
            if (StarRec_PAL_sprintf(p->buf + p->pos - 1, "   _%02d_%s", StarRec_PAL_strlen(n2), n2) < 0 ||
                StarRec_PAL_strncpy(p->buf + p->pos, v2, 2) == 0) {
                ret = 3;
            } else {
                p->pos = p->pos + StarRec_PAL_strlen(n2) + 7;
            }
        }
        if (ret == 0 && StarRec_PAL_strncpy(p->buf + p->pos - 1, ">", 1) == 0) {
            ret = 3;
        }
    }
    return ret;
}
