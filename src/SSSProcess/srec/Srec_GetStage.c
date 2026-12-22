/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void *internStarRec_PAL_realloc(void *data, unsigned int size);
void *StarRec_PAL_memcpy(void *to, const void *from, unsigned int size);
int DsrPhase_2582(void *f204) __asm__("FUN_0810e7ec");
int DsrPhase_GetF4(struct SrecPhase *phase) __asm__("FUN_0810b4cc");
void Srec_ScaleToFloat(const int *in, char *out, int count, struct SrecScale scale) __asm__("FUN_080c1528");
void Srec_GetStage(struct Srec *srec, int stage, unsigned short *size, void **data) __asm__("FUN_080c0364");

void Srec_GetStage(struct Srec *srec, int stage, unsigned short *size, void **data)
{
    int count;
    char *to;
    int item = 4;
    struct SrecScale scale;

    switch (stage) {
    case 2:
        count = DsrPhase_2582(srec->f204);
        *size = count * item + 4;
        break;
    case 3:
    case 4:
        count = DsrPhase_GetF4(srec->phase) + 1;
        *size = count * item + 4;
        break;
    case 5:
        count = srec->transform->size;
        *size = count * item + 4;
        break;
    case 6:
        count = srec->voices->candidates.nbest;
        *size = (item + 2) * count + 4;
        break;
    case 7:
        count = srec->voices->candidates.nbest;
        *size = count * 6 + 4;
        break;
    default:
        count = 0;
        *size = 4;
        break;
    }
    if (!srec->f720 || srec->f724 < *size) {
        srec->f720 = internStarRec_PAL_realloc(srec->f720, *size);
        if (!srec->f720)
            return;
        srec->f724 = *size;
    }
    *data = srec->f720;
    to = srec->f720;
    *to++ = stage;
    *to++ = srec->search->read->state;
    *to++ = count;
    switch (stage) {
    case 2:
        *to++ = 0;
        scale.mode = 0;
        scale.factor = 1.0f / 1024;
        Srec_ScaleToFloat(srec->search->read->values, to, count, scale);
        break;
    case 3:
        *to++ = 0;
        scale.mode = 0;
        scale.factor = 1.0f / 256;
        Srec_ScaleToFloat(srec->f224, to, count, scale);
        break;
    case 4:
        *to++ = 0;
        scale.mode = 0;
        scale.factor = 1.0f / 256;
        Srec_ScaleToFloat(srec->f232, to, count, scale);
        break;
    case 5:
        *to++ = 0;
        scale.mode = 0;
        scale.factor = 1.0f / 512;
        Srec_ScaleToFloat(srec->f240, to, count, scale);
        break;
    case 6:
        *to++ = 0;
        StarRec_PAL_memcpy(to, srec->voices->candidates.bestIds, count * 2);
        to += count * 2;
        scale.mode = 2;
        scale.factor = 0.00732421875f;
        Srec_ScaleToFloat(srec->voices->candidates.bestScores, to, count, scale);
        break;
    case 7:
        *to++ = 127;
        StarRec_PAL_memcpy(to, srec->voices->candidates.bestScores, count * 4);
        to += count * 4;
        StarRec_PAL_memcpy(to, srec->voices->candidates.bestIds, count * 2);
        break;
    }
}
