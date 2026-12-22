/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

extern struct LexFile *LexFile_first __asm__("d_0817fe20");

int LexFile_Release(struct LexFile *file)
{
    struct LexFile *prev = 0;
    struct LexFile *p;
    int err = 0;

    if (file == 0)
        return 0;
    for (p = LexFile_first; p != 0; p = p->next) {
        if (p == file) {
            if (--p->refs != 0)
                goto done;
            if (prev != 0)
                prev->next = p->next;
            else
                LexFile_first = p->next;
            LexTab_Free(&p->tab);
            LEX_FREE(p->data);
            internStarRec_PAL_free(p);
            goto done;
        }
        prev = p;
    }
    err = 20737;

done:
    return err;
}

