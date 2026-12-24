#include "scp.h"

char *StarRec_PAL_strchr(const char *s, int c);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size);
int sPtrDist(const char *a, const char *b) __asm__("FUN_000390c8");
int sField_Copy(const char *text, unsigned int index, char **out) __asm__("FUN_000391d8");

int sField_Copy(const char *text, unsigned int index, char **out)
{
    const char *start = text;
    const char *end = text;
    unsigned int i = 0;
    int ret = 0;
    int len;
    char *buf;

    if (start == NULL || end == NULL || text == NULL) {
        ret = 4;
    } else {
        for (; i <= index; i++) {
            start = end;
            if (i == 0) {
                end = StarRec_PAL_strchr(end, '|');
            } else {
                end = StarRec_PAL_strchr(end + 1, '|');
            }
        }
    }
    if (ret == 0) {
        if (start != NULL && index != 0) {
            start++;
        }
        if (text != NULL && end == NULL && index == 2) {
            end = text + StarRec_PAL_strlen(text);
        } else if (end == NULL) {
            ret = 4;
        }
    }
    if (out == NULL) {
        ret = 4;
    } else if (ret == 0 && end != NULL && start != NULL) {
        len = sPtrDist(end, start);
        if (len == 0) {
            *out = NULL;
        } else {
            buf = internStarRec_PAL_calloc(1, len + 1);
            if (buf == NULL) {
                ret = 6;
            } else {
                StarRec_PAL_strncpy(buf, start, len);
                buf[len] = 0;
            }
            *out = buf;
        }
    }
    return ret;
}
