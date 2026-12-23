/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int LexFind_Get(struct LexFind *find, const unsigned short *word, int len, int *found, void *a, void *b, void *c, void *d, int compound)
{
    char *out;
    int left;
    int more;
    int id;
    char *text;
    char *end;
    int size = len * 3 + 4;
    int again = 0;
    int ret;

    if (word == 0)
        return 0x5101;
    if (find->f148 == 0 || find->f160 < size) {
        void *p = internStarRec_PAL_realloc(find->f148, size);

        if (p == 0)
            return 0x5110;
        find->f148 = p;
        find->f160 = size;
    }
    if (compound != 0) {
        const unsigned short *w = word;
        int n = len;

        char *p = find->f148;

        out = p + 3;
        left = size - 3;
        p[0] = p[1] = p[2] = '&';
        while (n-- != 0) {
            if (UTF8_Code(*w++, &out, &left) != 0)
                return 0xd186;
        }
        *out = 0;
        ret = LexFind_GetText(find, find->f148, found, a, b, c, d);
        if (ret != 0)
            return ret;
        if (*found != 0) {
            ret = LexFind_HasNext(find, &more);
            if (ret != 0)
                return ret;
            if (more != 0) {
                int need;

                ret = LexFind_Peek(find, &id, (void **)&text, a, b);
                if (ret != 0)
                    return ret;
                need = StarRec_PAL_strlen(text) + 1;
                if (find->f232 == 0 || find->f244 < need) {
                    void *p = internStarRec_PAL_realloc(find->f232, need);

                    if (p == 0)
                        return 0x5110;
                    find->f232 = p;
                    find->f244 = need;
                }
                StarRec_PAL_strcpy(find->f232, text);
                again = 1;
            }
        }
    }
    {
        const unsigned short *w = word;
        int n = len;

        end = find->f148;
        while (n-- != 0) {
            if (UTF8_Code(*w++, &end, &size) != 0)
                return 0xd186;
        }
        *end = 0;
        ret = LexFind_GetText(find, find->f148, found, a, b, c, d);
        find->f360 = again;
        return ret;
    }
}
