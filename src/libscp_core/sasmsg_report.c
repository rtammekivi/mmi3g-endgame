#include "scp.h"

struct SasSink;
typedef struct SasSink {
    int a0[4];
    int (*report)(struct SasSink *self, void *svc, const char *channel, const char *text);
} SasSink;

typedef struct SasInner {
    int a0[7];
    SasSink *sink;
    int a32[3];
    const char *detail;
} SasInner;

typedef struct SasSvc {
    int a0[4];
    SasInner *inner;
} SasSvc;

void sSasMsg_Report(SasSvc *s, const char *a, const char *b) __asm__("FUN_00038624");

void sSasMsg_Report(SasSvc *s, const char *a, const char *b)
{
    SasInner *h;
    int len;
    char *buf;
    SasSink *k;

    if (s != NULL) {
        h = s->inner;
        if (h != NULL && h->sink != NULL) {
            if (a == NULL || b == NULL) {
            } else {
                len = StarRec_PAL_strlen(a) + StarRec_PAL_strlen(b) + 3;
                if (h->detail != NULL) {
                    len += StarRec_PAL_strlen(h->detail) + 3;
                }
                buf = internStarRec_PAL_calloc(1, len);
                if (buf != NULL) {
                    StarRec_PAL_strcpy(buf, a);
                    StarRec_PAL_strcat(buf, " ");
                    StarRec_PAL_strcat(buf, b);
                    if (h->detail != NULL) {
                        StarRec_PAL_strcat(buf, " (");
                        StarRec_PAL_strcat(buf, h->detail);
                        StarRec_PAL_strcat(buf, ")");
                    }
                    StarRec_PAL_strcat(buf, ";");
                    k = h->sink;
                    k->report(k, s, "SASSubChannel", buf);
                    internStarRec_PAL_free(buf);
                }
            }
        }
    }
}
