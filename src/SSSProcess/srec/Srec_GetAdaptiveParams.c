/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

int DsrPhase_GetF4(struct SrecPhase *phase) __asm__("FUN_0810b4cc");
int *DsrPhase_GetF12(struct SrecMean *mean) __asm__("FUN_0810c8d4");
int DsrPhase_2524(struct SrecScores *scores) __asm__("FUN_0810b924");
int *DsrPhase_GetF16(struct SrecScores *scores) __asm__("FUN_0810b914");
int DsrPhase_GetF24(struct SrecScores *scores) __asm__("FUN_0810b93e");
void EncoderWbe11_1589(struct Segmenter *search, int *f4, int *f8, int *f12) __asm__("FUN_080b266c");
int ident_get(void *ident, const char *name, int *value, int *size);
char *StarRec_PAL_strcpy(char *to, const char *from);
int Srec_IsTrainingReady(struct Srec *srec) __asm__("FUN_080b8d28");
int Srec_GetSaveSize(struct Srec *srec) __asm__("FUN_080b56a4");
struct SrecHeader Srec_MakeHeader(const unsigned char *data, int size) __asm__("FUN_080b5564");
int Srec_GetAdaptiveParams(struct Srec *srec, unsigned char *data) __asm__("FUN_080b5a38");

extern char s_08161120[], s_081611ec[], s_081614d0[], s_081614e4[], s_081614f8[], s_081614fc[];

int Srec_GetAdaptiveParams(struct Srec *srec, unsigned char *data)
{
    struct SrecAdaptive *out = (struct SrecAdaptive *)data;
    int size = Srec_GetSaveSize(srec);
    int *from = DsrPhase_GetF12(srec->mean);
    int *end = from + DsrPhase_GetF4(srec->phase);
    int *to = (int *)((char *)out + sizeof(struct SrecAdaptive));
    int *values;
    int count;
    int i;
    int error;
    int length;

    while (from < end) {
        *to = *from;
        to++;
        from++;
    }
    count = DsrPhase_2524(srec->phase2);
    if (count > 0) {
        int *list = to;

        values = DsrPhase_GetF16(srec->phase2);
        for (i = 0; i < count; i++)
            list[i] = values[i];
    }
    out->f72 = srec->mean->f4;
    EncoderWbe11_1589(srec->search, &out->f60, &out->f56, &out->f64);
    out->f68 = srec->f692;
    out->f80 = DsrPhase_GetF24(srec->phase2);
    out->count = count;
    error = ident_get(srec->ident, s_08161120, &out->add, &length);
    if (error) {
        StarRec_PAL_strcpy(srec->message, s_081614d0);
        return 21;
    }
    error = ident_get(srec->ident, s_081611ec, &out->inv, &length);
    if (error) {
        StarRec_PAL_strcpy(srec->message, s_081614e4);
        return 21;
    }
    if (Srec_IsTrainingReady(srec) == 1) {
        error = ident_get(srec->ident, s_081614f8, &out->ptv, &length);
        if (error) {
            StarRec_PAL_strcpy(srec->message, s_081614fc);
            return 21;
        }
    } else {
        out->ptv = 0;
    }
    out->header = Srec_MakeHeader(data, size);
    return 0;
}
