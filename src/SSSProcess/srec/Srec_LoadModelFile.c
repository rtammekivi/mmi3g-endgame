/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

unsigned int StarRec_PAL_strlen(const char *text);
char *StarRec_PAL_strcpy(char *to, const char *from);
char *StarRec_PAL_strcat(char *to, const char *from);
void StarRec_PAL_UnmapFile(void **file, int *size);
int ident_get(void *ident, const char *name, void *value, int *size);
void Srec_007(void *ident) __asm__("FUN_080b38d4");
int Srec_009(void **file, const char *name, int *size, void **data) __asm__("FUN_080b3a30");
int ModelParams_Load(void *data, const char *name, void *ident,
                     struct SrecModelParams **params) __asm__("FUN_080ff0cc");
void StarRec_Free(struct SrecModelParams **params) __asm__("FUN_080fefe8");
struct SrecPhon *Srec_CreatePhon(int *version, void *sizes, void *lexicon, void *models, int f52, int f56, int f60,
                                 int nstates, int f4576, int nframes, int *missing) __asm__("FUN_080c454c");
void Srec_FreePhon(struct SrecPhon **phon) __asm__("FUN_080c5c78");
void SAIPDevCBData_2415(struct SrecLexicon *lexicon, int value) __asm__("FUN_08104204");
void *LexCols_Load(void *data) __asm__("FUN_08105564");
void LexCols_Free(struct SrecText **columns) __asm__("FUN_08105518");
unsigned short G2p_Create(struct Srec *srec, int *handle, int size) __asm__("FUN_08107ec0");
unsigned short G2p_Free(int *handle) __asm__("FUN_08107d98");
int TtsData_Load(void *data, struct SrecVoices *voices) __asm__("FUN_080cbf34");
int Srec_LoadModelFile(struct Srec *srec, const char *name, int mapped) __asm__("FUN_080b458c");

extern char s_08161124[];

extern char s_0816108c[], s_08161118[], s_08161128[], s_08161204[], s_081612a8[], s_081612bc[], s_081612d0[],
    s_081612ec[], s_08161320[], s_0816134c[], s_08161370[], s_081613a0[], s_081613b0[], s_081613c4[], s_081613e4[],
    s_08161438[], s_08161450[];

int Srec_LoadModelFile(struct Srec *srec, const char *name, int mapped)
{
    int error = 1;
    int size;
    struct SrecModelParams *params;

    if (!name || !StarRec_PAL_strlen(name)) {
        name = s_08161124;
    } else if (!mapped) {
        error = ModelParams_Load(0, name, srec->ident, &srec->modelParams);
    } else {
        void *file = 0;
        int length = 0;
        void *data = 0;

        if (!Srec_009(&file, name, &length, &data)) {
            error = ModelParams_Load(data, (const char *)length, srec->ident, &srec->modelParams);
            StarRec_PAL_UnmapFile(&file, &length);
        }
    }
    if (error) {
        int result;

        switch (error) {
        case 1:
            StarRec_PAL_strcpy(srec->message, s_08161128);
            StarRec_PAL_strcat(srec->message, name);
            StarRec_PAL_strcat(srec->message, s_081612a8);
            result = 8;
            break;
        case 2:
            StarRec_PAL_strcpy(srec->message, s_08161128);
            StarRec_PAL_strcat(srec->message, name);
            StarRec_PAL_strcat(srec->message, s_081612bc);
            result = 8;
            break;
        case 4:
            StarRec_PAL_strcpy(srec->message, s_08161128);
            StarRec_PAL_strcat(srec->message, name);
            StarRec_PAL_strcat(srec->message, s_081612d0);
            result = 9;
            break;
        case 7:
            StarRec_PAL_strcpy(srec->message, s_08161128);
            StarRec_PAL_strcat(srec->message, name);
            StarRec_PAL_strcat(srec->message, s_081612ec);
            result = 8;
            break;
        case 5:
            StarRec_PAL_strcpy(srec->message, s_08161128);
            StarRec_PAL_strcat(srec->message, name);
            StarRec_PAL_strcat(srec->message, s_08161320);
            result = 10;
            break;
        case 6:
            StarRec_PAL_strcpy(srec->message, s_08161128);
            StarRec_PAL_strcat(srec->message, name);
            StarRec_PAL_strcat(srec->message, s_0816134c);
            result = 8;
            break;
        case 9:
            StarRec_PAL_strcpy(srec->message, s_08161128);
            StarRec_PAL_strcat(srec->message, name);
            StarRec_PAL_strcat(srec->message, s_08161370);
            result = 8;
            break;
        default:
            StarRec_PAL_strcpy(srec->message, s_08161128);
            StarRec_PAL_strcat(srec->message, name);
            StarRec_PAL_strcat(srec->message, s_081613a0);
            result = 21;
        }
        Srec_007(srec->ident);
        return result;
    }
    srec->flags = 1;
    if (ident_get(srec->ident, s_08161118, &srec->f548, &size)) {
        StarRec_PAL_strcpy(srec->message, s_081613b0);
        StarRec_Free(&srec->modelParams);
        Srec_007(srec->ident);
        return 21;
    }
    {
        int length;
        int missing;
        unsigned short code;

        if (!srec->f556[1]) {
            missing = ident_get(srec->ident, s_08161204, &srec->f556[0], &length);
            srec->f556[1] = !missing;
        }
        params = srec->modelParams;
        if (params->dtmf->f8 >= 0) {
            StarRec_PAL_strcpy(srec->message, s_081613c4);
            StarRec_Free(&srec->modelParams);
            Srec_007(srec->ident);
            return 21;
        }
        missing = 0;
        srec->lex = Srec_CreatePhon(0, params->dtmf, params->lexicon, params->models, srec->params->nstates,
                                    srec->params->f88, srec->params->f92, srec->nstates, srec->f1168, srec->nframes,
                                    &missing);
        if (!srec->lex) {
            if (missing == 1) {
                StarRec_PAL_strcpy(srec->message, s_081613e4);
                StarRec_Free(&srec->modelParams);
                Srec_007(srec->ident);
                return 46;
            }
            StarRec_PAL_strcpy(srec->message, s_0816108c);
            StarRec_Free(&srec->modelParams);
            Srec_007(srec->ident);
            return 9;
        }
        srec->f1188[1] = 1;
        SAIPDevCBData_2415(srec->lex->lexicon, srec->f1188[1]);
        if (params->parser) {
            srec->parser = LexCols_Load(params->parser);
            if (!srec->parser) {
                StarRec_PAL_strcpy(srec->message, s_0816108c);
                Srec_FreePhon(&srec->lex);
                StarRec_Free(&srec->modelParams);
                Srec_007(srec->ident);
                return 9;
            }
        }
        if (params->f28) {
            srec->f260 = params->f28;
            code = G2p_Create(srec, &srec->f264, 1024);
            if (code) {
                StarRec_PAL_strcpy(srec->message, s_08161438);
                LexCols_Free(&srec->parser);
                Srec_FreePhon(&srec->lex);
                StarRec_Free(&srec->modelParams);
                Srec_007(srec->ident);
                return 9;
            }
        }
        if (params->prototypes) {
            if (TtsData_Load(params->prototypes, srec->voices)) {
                StarRec_PAL_strcpy(srec->message, s_08161450);
                G2p_Free(&srec->f264);
                LexCols_Free(&srec->parser);
                Srec_FreePhon(&srec->lex);
                StarRec_Free(&srec->modelParams);
                Srec_007(srec->ident);
                return 9;
            }
        }
    }
    return 0;
}
