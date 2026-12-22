/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

char *StarRec_PAL_strcpy(char *to, const char *from);
void *StarRec_PAL_memcpy(void *to, const void *from, unsigned int size);
int DsrPhase_2582(void *f204) __asm__("FUN_0810e7ec");
int DsrPhase_GetF4(struct SrecPhase *phase) __asm__("FUN_0810b4cc");
void Srec_ScaleToInt(const void *in, int *out, int count, struct SrecScale scale) __asm__("FUN_080c13a0");
int Srec_SetStage(struct Srec *srec, int stage, unsigned short size, unsigned char *data) __asm__("FUN_080c0790");

extern char s_08161744[], s_08161758[], s_08161770[];

int Srec_SetStage(struct Srec *srec, int stage, unsigned short size, unsigned char *data)
{
    int count;
    int expected;
    int format;
    int item = 4;
    struct SrecScale scale;

    if (*data++ != (unsigned char)stage) {
        StarRec_PAL_strcpy(srec->message, s_08161744);
        return -64;
    }
    srec->search->current->state = *data++;
    switch (stage) {
    case 2:
        count = DsrPhase_2582(srec->f204);
        expected = item * count + 4;
        break;
    case 3:
    case 4:
        count = DsrPhase_GetF4(srec->phase) + 1;
        expected = item * count + 4;
        break;
    case 5:
        count = srec->transform->size;
        expected = item * count + 4;
        break;
    case 6:
    case 7:
        count = *data;
        if (count <= 0)
            count = 1;
        if (count > 10)
            count = 10;
        expected = size;
        break;
    default:
        count = 0;
        expected = 4;
        break;
    }
    if (size != expected || *data != count) {
        StarRec_PAL_strcpy(srec->message, s_08161758);
        return -65;
    }
    data++;
    format = *data++;
    switch (stage) {
    case 2:
        if (format == 10) {
            StarRec_PAL_memcpy(srec->search->current->values, data, count * item);
        } else if (format == 0) {
            scale.mode = 0;
            scale.factor = 1024;
            Srec_ScaleToInt(data, srec->search->current->values, count, scale);
        } else {
            StarRec_PAL_strcpy(srec->message, s_08161770);
            return -66;
        }
        break;
    case 3:
        if (format == 8) {
            StarRec_PAL_memcpy(srec->f224, data, count * item);
        } else if (format == 0) {
            scale.mode = 0;
            scale.factor = 256;
            Srec_ScaleToInt(data, srec->f224, count, scale);
        } else {
            StarRec_PAL_strcpy(srec->message, s_08161770);
            return -66;
        }
        break;
    case 4:
        if (format == 8) {
            StarRec_PAL_memcpy(srec->f232, data, count * item);
        } else if (format == 0) {
            scale.mode = 0;
            scale.factor = 256;
            Srec_ScaleToInt(data, srec->f232, count, scale);
        } else {
            StarRec_PAL_strcpy(srec->message, s_08161770);
            return -66;
        }
        break;
    case 5:
        if (format == 9) {
            StarRec_PAL_memcpy(srec->f240, data, count * item);
        } else if (format == 0) {
            scale.mode = 0;
            scale.factor = 512;
            Srec_ScaleToInt(data, srec->f240, count, scale);
        } else {
            StarRec_PAL_strcpy(srec->message, s_08161770);
            return -66;
        }
        break;
    case 6:
        srec->voices->candidates.nbest = count;
        srec->voices->candidates.count = count;
        StarRec_PAL_memcpy(srec->voices->candidates.bestIds, data, count * 2);
        StarRec_PAL_memcpy(srec->voices->candidates.ids, data, count * 2);
        data += count * 2;
        if (format == 127) {
            StarRec_PAL_memcpy(srec->voices->candidates.bestScores, data, count * item);
            StarRec_PAL_memcpy(srec->voices->candidates.scores, data, count * item);
        } else if (format == 0) {
            scale.mode = 1;
            scale.factor = 136.53334f;
            Srec_ScaleToInt(data, srec->voices->candidates.bestScores, count, scale);
            Srec_ScaleToInt(data, srec->voices->candidates.scores, count, scale);
        } else {
            StarRec_PAL_strcpy(srec->message, s_08161770);
            return -66;
        }
        break;
    case 7:
        srec->voices->candidates.nbest = count;
        srec->voices->candidates.count = count;
        if (format == 127) {
            StarRec_PAL_memcpy(srec->voices->candidates.bestScores, data, count * 4);
            StarRec_PAL_memcpy(srec->voices->candidates.scores, data, count * 4);
            data += count * 4;
        } else if (format == 0) {
            scale.mode = 1;
            scale.factor = 136.53334f;
            Srec_ScaleToInt(data, srec->voices->candidates.bestScores, count, scale);
            Srec_ScaleToInt(data, srec->voices->candidates.scores, count, scale);
            data += count * 4;
        } else {
            StarRec_PAL_strcpy(srec->message, s_08161770);
            return -66;
        }
        StarRec_PAL_memcpy(srec->voices->candidates.bestIds, data, count * 2);
        StarRec_PAL_memcpy(srec->voices->candidates.ids, data, count * 2);
        break;
    }
    srec->f612 = 1;
    return 0;
}
