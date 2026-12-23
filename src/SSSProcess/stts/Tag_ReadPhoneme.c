/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Tag_ReadPhoneme(char *alphabet, char *ph, char *body, const char **pos) __asm__("FUN_080e0cfc");

extern char s_0816524c[], s_0816521c[], s_08165228[], s_0816523c[], s_08165248[];

int Tag_ReadPhoneme(char *alphabet, char *ph, char *body, const char **pos)
{
    int ret = 0;
    int size = 0;
    const char *p = *pos;
    int id = 0;
    int done = 0;
    int havePh = 0;
    unsigned int count;
    char end[100];

    *ph = 0;
    *alphabet = 0;
    count = 0;
    if (Tag_Match(s_0816524c, &p) != 0) {
        ret = 1;
    } else {
        do {
            if (Tag_SkipSpace(&p) != 0)
                ret = 1;
            if (Tag_FindNameEnd(p, &size) != 0 || Tag_GetAttribute(p, size, &id) != 0) {
                ret = 1;
            } else {
                switch (id) {
                case 3:
                    if (count > 1 || Tag_ReadAttribute(s_0816521c, alphabet, &p) != 0) {
                        ret = 1;
                    } else if (Tag_IsClose(p) == 0) {
                        if (havePh == 1)
                            done = 1;
                        else
                            ret = 1;
                    } else {
                        count++;
                    }
                    break;
                case 5:
                    if (count > 1 || Tag_ReadIdAttribute(s_08165228, ph, &p) != 0) {
                        ret = 1;
                    } else if (Tag_IsClose(p) == 0) {
                        done = 1;
                    } else {
                        count++;
                        havePh = 1;
                    }
                    break;
                default:
                    ret = 1;
                    break;
                }
            }
        } while ((done ^ 1) & (ret ^ 1));
        if (done & (ret ^ 1)) {
            StarRec_PAL_sprintf(end, s_0816523c, s_0816524c);
            if (Tag_SkipSpace(&p) != 0 || Tag_Match(s_08165248, &p) != 0)
                ret = 1;
            else if (Tag_CopyUntil(end, body, &p) != 0 || Tag_SkipSpace(&p) != 0 || Tag_Match(s_08165248, &p) != 0)
                ret = 1;
            else
                *pos = p;
        }
    }
    return ret;
}
