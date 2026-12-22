/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

int StarRec_PAL_strcmp(const char *a, const char *b);
char *StarRec_PAL_strcpy(char *to, const char *from);
int ident_get(void *ident, const char *name, int *value, int *size);
void EncoderWbe11_1588(struct Segmenter *search, int f4, int f8, int f12) __asm__("FUN_080b265c");
void NoiseModel_SetMean(struct SrecMean *mean, const int *values) __asm__("FUN_0810c8e4");
int DsrPhase_GetF4(struct SrecPhase *phase) __asm__("FUN_0810b4cc");
int DsrPhase_2524(struct SrecScores *scores) __asm__("FUN_0810b924");
void ScoreBlock_SetValues(struct SrecScores *scores, const int *values) __asm__("FUN_0810b954");
void DsrPhase_SetF20(struct SrecScores *scores, int value) __asm__("FUN_0810b9ac");
int Srec_IsTrainingReady(struct Srec *srec) __asm__("FUN_080b8d28");
int Srec_GetSaveSize(struct Srec *srec) __asm__("FUN_080b56a4");
struct SrecHeader Srec_MakeHeader(const unsigned char *data, int size) __asm__("FUN_080b5564");
int Srec_SetAdaptiveParams(struct Srec *srec, const unsigned char *data) __asm__("FUN_080b56fc");

extern char s_08161120[], s_081611ec[], s_081614d0[], s_081614e4[], s_081614f8[], s_081614fc[], s_08161510[],
    s_08161520[];

int Srec_SetAdaptiveParams(struct Srec *srec, const unsigned char *data)
{
    const struct SrecAdaptive *in = (const struct SrecAdaptive *)data;
    int size = Srec_GetSaveSize(srec);
    const struct SrecHeader *saved = &in->header;
    const int *values;
    int add;
    int inv;
    int ptv;
    int error;
    int length;
    struct SrecHeader header;
    int result;

    header = Srec_MakeHeader(data, size);
    result = 11;
    if (StarRec_PAL_strcmp(saved->magic,
                           header.magic) == 0 && saved->magic[32] == header.magic[32] && saved->version == header.version && saved->format == header.format && saved->checksum == header.checksum && saved->size == header.size) {
        EncoderWbe11_1588(srec->search, in->f60, in->f56, in->f64);
        srec->f692 = in->f68;
        srec->mean->f4 = in->f72;
        NoiseModel_SetMean(srec->mean, (const int *)(in + 1));
        result = 0;
        if (in->count > 0) {
            if (Srec_IsTrainingReady(srec) == 1 && in->count == DsrPhase_2524(srec->phase2)) {
                error = ident_get(srec->ident, s_08161120, &add, &length);
                if (error) {
                    StarRec_PAL_strcpy(srec->message, s_081614d0);
                    return 21;
                }
                error = ident_get(srec->ident, s_081611ec, &inv, &length);
                if (error) {
                    StarRec_PAL_strcpy(srec->message, s_081614e4);
                    return 21;
                }
                error = ident_get(srec->ident, s_081614f8, &ptv, &length);
                if (error) {
                    StarRec_PAL_strcpy(srec->message, s_081614fc);
                    return 21;
                }
                if (in->add == add && in->inv == inv && in->ptv == ptv) {
                    values = (const int *)(in + 1) + DsrPhase_GetF4(srec->phase);
                    ScoreBlock_SetValues(srec->phase2, values);
                    DsrPhase_SetF20(srec->phase2, in->f80);
                } else {
                    StarRec_PAL_strcpy(srec->message, s_08161510);
                    result = 11;
                }
            } else {
                StarRec_PAL_strcpy(srec->message, s_08161520);
                result = 11;
            }
        }
    }
    return result;
}
