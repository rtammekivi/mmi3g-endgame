/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

struct LexiconEntry {
    int f0[18];
};

struct LexiconModel {
    int f0[14];
};

struct LexiconData {
    int size;
    int f4[3];
    struct LexiconModel *models;
};

struct Lexicon {
    struct LexiconData *data;
    int size;
    int f8;
    char *f12;
    int f16;
    int f20;
    void *f24;
    int f28[2];
    void *f36;
    int f40[2];
    void *f48;
    int f52;
    int f56;
    void *f60;
    int f64;
    int f68;
    void *f72;
    int f76[4];
    void *f92;
    int f96[2];
    void *f104;
    int f108[22];
    int f196;
    short f200;
    double f204;
    int f212[3];
    int f224;
    struct LexiconEntry *entries;
    int entrySize;
    int entryCount;
    int f240;
    unsigned short bits[10];
    int f264[129];
    int f780;
};

struct LexiconOwner {
    int f0[65];
    struct LexiconData *data;
    int f264[235];
    int trace;
    const char *traceFile;
};

extern void *Lex_log __asm__("d_0817fe24");
extern int trace_tables __asm__("d_08180bd0");
extern int trace_calls __asm__("d_08180bd4");
extern int trace_names __asm__("d_08180bd8");
extern int trace_steps __asm__("d_08180bdc");
extern int trace_count __asm__("d_08180be0");
extern const char *trace_file __asm__("d_08180be4");

int StarRec_PAL_printf(const char *format, ...);
void *StarRec_PAL_fopen(const char *name, const char *mode);
void LexiconEntry_Init(struct LexiconEntry *entry) __asm__("FUN_08112d22");
int LexiconEntry_Load(struct LexiconModel *model, int size, struct LexiconEntry *entry) __asm__("FUN_08112d88");
int Lexicon_Free(struct Lexicon **handle) __asm__("FUN_08107d98");
int Lexicon_Create(struct LexiconOwner *owner, struct Lexicon **handle, int size) __asm__("FUN_08107ec0");

int Lexicon_Create(struct LexiconOwner *owner, struct Lexicon **handle, int size)
{
    struct LexiconData *data = owner->data;
    struct Lexicon *lex;
    int err = 0;
    int i;

    lex = internStarRec_PAL_malloc(sizeof(struct Lexicon));
    *handle = lex;
    if (lex != 0) {
        lex->data = data;
        lex->size = data->size;
        lex->f8 = size;
        lex->f36 = 0;
        lex->f24 = 0;
        lex->f12 = 0;
        lex->f60 = 0;
        lex->f48 = 0;
        lex->f56 = -1;
        lex->f68 = -1;
        lex->entries = 0;
        lex->f780 = 0;
        lex->f92 = 0;
        lex->f72 = 0;
        err = DynBuf_InitString(&lex->f12, &lex->f20, &lex->f16, 100, "InitSession");
        lex->f104 = 0;
        lex->f200 = 0;
        lex->f196 = 0;
        lex->f224 = 0;
        lex->f204 = -0.7;
        err = DynBuf_SetCount((void **)&lex->entries, &lex->entrySize, &lex->entryCount, sizeof(struct LexiconEntry),
                              lex->size, 5, "InitSession: alloc ArrayCrtSession");
        if (err != 0)
            goto done;
        for (i = 0; i < lex->entryCount; i++)
            LexiconEntry_Init(&lex->entries[i]);
        for (i = 0; i < lex->entryCount; i++) {
            err = LexiconEntry_Load(&data->models[i], size, &lex->entries[i]);
            if (err != 0)
                goto done;
        }
        for (i = 0; i < 10; i++)
            lex->bits[i] = 1 << i;
        if (trace_calls != 0)
            StarRec_PAL_printf("G2P Session Initialized!\n");
        trace_names = owner->trace > 0;
        trace_steps = owner->trace > 49;
        trace_tables = owner->trace > 99;
        trace_calls = 0;
        trace_file = owner->traceFile;
        trace_count = 0;
        if (trace_tables || trace_names)
            Lex_log = StarRec_PAL_fopen(trace_file, "w");
        else
            Lex_log = 0;
    } else {
        err = 0xd310;
    }

done:
    if (err != 0)
        Lexicon_Free(handle);
    return err;
}
