#include "scp.h"

typedef struct RbOwner {
    int a[6];
    void *router;
} RbOwner;

typedef struct RbStr {
    char *buf;
    int len;
} RbStr;

int dynstring_init(RbStr **pds);
int dynstring_deInit(RbStr **pds);
int GCFString_Escape(const char *in, RbStr *out);
extern const char *kCtrlErro __asm__("d_00059b88") __attribute__((visibility("hidden")));
extern const char *kCtrlInfo __asm__("d_00059b8c") __attribute__((visibility("hidden")));
extern const char *kMsgOpen __asm__("d_00059b90") __attribute__((visibility("hidden")));
extern const char *kArrow __asm__("d_00059b94") __attribute__((visibility("hidden")));
extern const char *kMsgClose __asm__("d_00059b98") __attribute__((visibility("hidden")));
int sRouter_AllocBuf(void *o, int size, char **out) __asm__("FUN_000093c0");

int sRouter_Build(RbOwner *o, const char *b, const char *c, const char *d, unsigned int e, char **out)
    __asm__("FUN_00009580");

int sRouter_Build(RbOwner *o, const char *b, const char *c, const char *d, unsigned int e, char **out)
{
    int ret = 0;
    RbStr *s1 = NULL;
    RbStr *s2 = NULL;
    char *buf = NULL;
    int total;

    if (o == NULL) {
        ret = 2;
    } else if (b == NULL) {
        ret = 2;
    } else if (*b == 0) {
        ret = 2;
    } else if (c == NULL) {
        ret = 2;
    } else if (e > 1) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else {
      if (o->router == NULL) {
        ret = 2;
      } else {
        if (dynstring_init(&s1) != 0) {
            ret = 12;
        } else {
            if (e == 0) {
                total = StarRec_PAL_strlen(kCtrlErro);
            } else {
                total = StarRec_PAL_strlen(kCtrlInfo);
            }
            total += StarRec_PAL_strlen(b);
            total += StarRec_PAL_strlen(kMsgOpen);
            if (GCFString_Escape(c, s1) != 0) {
                ret = 12;
            } else {
                total += s1->len;
                if (d != NULL) {
                    if (dynstring_init(&s2) != 0 || GCFString_Escape(d, s2) != 0) {
                        ret = 12;
                    } else {
                        total += StarRec_PAL_strlen(kArrow);
                        total += s2->len;
                    }
                }
                if (ret == 0) {
                    total += StarRec_PAL_strlen(kMsgClose);
                    if (sRouter_AllocBuf(o, total + 1, &buf) != 0) {
                        ret = 12;
                    } else {
                        if (e == 0) {
                            StarRec_PAL_strcpy(buf, kCtrlErro);
                        } else {
                            StarRec_PAL_strcpy(buf, kCtrlInfo);
                        }
                        StarRec_PAL_strcat(buf, b);
                        StarRec_PAL_strcat(buf, kMsgOpen);
                        StarRec_PAL_strcat(buf, s1->buf);
                        if (s2 != NULL) {
                            StarRec_PAL_strcat(buf, kArrow);
                            StarRec_PAL_strcat(buf, s2->buf);
                        }
                        StarRec_PAL_strcat(buf, kMsgClose);
                        *out = buf;
                    }
                }
            }
        }
      }
    if (s1 != NULL) {
        if (dynstring_deInit(&s1) != 0) {
            ret = 12;
        }
    }
    if (s2 != NULL) {
        if (dynstring_deInit(&s2) != 0) {
            ret = 12;
        }
    }
    }
    return ret;
}
