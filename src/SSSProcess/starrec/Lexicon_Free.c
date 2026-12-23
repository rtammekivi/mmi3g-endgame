/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

struct LexiconEntry {
    int f0[18];
};

struct Lexicon {
    int f0[3];
    void *f12;
    int f16[2];
    void *f24;
    int f28[2];
    void *f36;
    int f40[2];
    void *f48;
    int f52[2];
    void *f60;
    int f64[2];
    void *f72;
    int f76[4];
    void *f92;
    int f96[2];
    void *f104;
    int f108[30];
    struct LexiconEntry *entries;
    int entrySize;
    int entryCount;
};

extern void *Lex_log __asm__("d_0817fe24");

void LexiconEntry_Free(struct LexiconEntry *entry) __asm__("FUN_08112d44");
int Lexicon_Free(struct Lexicon **handle) __asm__("FUN_08107d98");

int Lexicon_Free(struct Lexicon **handle)
{
    struct Lexicon *lex = *handle;
    int i;

    if (lex != 0) {
        if (lex->entries != 0) {
            for (i = 0; i < lex->entryCount; i++)
                LexiconEntry_Free(&lex->entries[i]);
        }
        if (lex->f12 != 0)
            LEX_FREE(lex->f12);
        if (lex->entries != 0)
            LEX_FREE(lex->entries);
        if (lex->f24 != 0)
            LEX_FREE(lex->f24);
        if (lex->f36 != 0)
            LEX_FREE(lex->f36);
        if (lex->f48 != 0)
            LEX_FREE(lex->f48);
        if (lex->f60 != 0)
            LEX_FREE(lex->f60);
        if (lex->f72 != 0)
            LEX_FREE(lex->f72);
        if (lex->f92 != 0)
            LEX_FREE(lex->f92);
        if (lex->f104 != 0)
            LEX_FREE(lex->f104);
        if (Lex_log != 0) {
            StarRec_PAL_fclose(Lex_log);
            Lex_log = 0;
        }
        if (*handle != 0)
            LEX_FREE(*handle);
    }
    return 0;
}
