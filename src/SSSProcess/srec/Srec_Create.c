/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void *internStarRec_PAL_malloc(unsigned int size);
void LexFind_Init(void *find) __asm__("FUN_08106c68");
void Srec_SetWordOutput(struct SrecSession *session, struct SrecOutput output) __asm__("FUN_080c0e80");
void Srec_SetPhoneOutput(struct SrecSession *session, struct SrecOutput output) __asm__("FUN_080c0eba");
void DsrPhase_Nop(int value) __asm__("FUN_0810e340");
int Srec_013(int profile, int id, const char *name) __asm__("FUN_080b5230");
int init_string_lists(int *lists) __asm__("FUN_080bf508");
unsigned short UniConv_Normalization_Init(void **normalization);
void Srec_Free(struct Srec **handle) __asm__("FUN_080b524c");
int Srec_Create(struct Srec **handle) __asm__("FUN_080b4d24");

extern char s_08161470[], s_08161474[], s_0816147c[], s_08161484[], s_08161488[], s_0816148c[], s_08161490[],
    s_08161494[], s_08161498[], s_0816149c[], s_081614a0[], s_081614a4[], s_081614a8[], s_081614ac[], s_081614b4[],
    s_081614bc[];

int Srec_Create(struct Srec **handle)
{
    int error;
    int i;
    struct Srec *srec;
    struct SrecSession *session;
    struct SrecOutput output;
    const char *name;
    unsigned short code;

    *handle = internStarRec_PAL_calloc(1, sizeof(struct Srec));
    if (!*handle)
        return 1;
    srec = *handle;
    (*handle)->f1092 = 0;
    (*handle)->f1104 = 0;
    (*handle)->f1096 = 0;
    (*handle)->f1108 = -1;
    (*handle)->text = 0;
    (*handle)->textSize = -1;
    (*handle)->normalization = 0;
    srec->find = internStarRec_PAL_malloc(364);
    if (!srec->find) {
        Srec_Free(handle);
        return 1;
    }
    LexFind_Init(srec->find);
    session = &srec->session;
    session->running = 0;
    session->f4 = 0;
    session->pcm = 0;
    session->maxDelay = 1024;
    session->delay = 0;
    session->delayBuffer = internStarRec_PAL_calloc(1024, sizeof(short));
    if (!session->delayBuffer) {
        Srec_Free(handle);
        return 1;
    }
    session->delayed = session->delayBuffer;
    output.context = 0;
    output.user = 0;
    output.print = 0;
    Srec_SetWordOutput(session, output);
    Srec_SetPhoneOutput(session, output);
    session->f160 = 0;
    srec->f16 = 256;
    srec->frame = 0;
    srec->f612 = 0;
    srec->f620 = 0;
    srec->f624 = 0;
    srec->f628 = 0;
    srec->f632 = 0;
    srec->f636 = 0;
    srec->samples = 0;
    srec->nsamples = 0;
    srec->f648 = 0;
    srec->training = 0;
    srec->f608 = 0;
    srec->sink.write = 0;
    srec->sinks[0].write = 0;
    srec->sinks[1].write = 0;
    srec->sinks[2].write = 0;
    srec->sinks[3].write = 0;
    srec->sinks[4].write = 0;
    srec->sinks[5].write = 0;
    srec->f720 = 0;
    srec->f724 = 0;
    srec->message[0] = 0;
    srec->f1148[0] = 0;
    srec->nstates = 10;
    srec->nframes = 2000;
    srec->f1172 = 2000;
    srec->f1188[1] = 0;
    DsrPhase_Nop(30);
    error = Srec_013(*&srec->profile, 16, 0);
    if (error) {
        Srec_Free(handle);
        return error;
    }
    for (i = 0; i <= 15; i++) {
        switch (i) {
        case 0:
            name = s_08161470;
            break;
        case 1:
            name = s_08161474;
            break;
        case 2:
            name = s_0816147c;
            break;
        case 3:
            name = s_08161484;
            break;
        case 4:
            name = s_08161488;
            break;
        case 5:
            name = s_0816148c;
            break;
        case 6:
            name = s_08161490;
            break;
        case 7:
            name = s_08161494;
            break;
        case 8:
            name = s_08161498;
            break;
        case 9:
            name = s_0816149c;
            break;
        case 10:
            name = s_081614a0;
            break;
        case 11:
            name = s_081614a4;
            break;
        case 12:
            name = s_081614a8;
            break;
        case 13:
            name = s_081614ac;
            break;
        case 14:
            name = s_081614b4;
            break;
        case 15:
            name = s_081614bc;
            break;
        default:
            name = 0;
        }
        if (!name)
            continue;
        error = Srec_013(srec->profile, i, name);
        if (error) {
            Srec_Free(handle);
            return error;
        }
    }
    Srec_013(srec->profile, 42, 0);
    error = init_string_lists(&srec->f1180);
    if (error) {
        Srec_Free(handle);
        return error;
    }
    code = UniConv_Normalization_Init(&(*handle)->normalization);
    if (code) {
        Srec_Free(handle);
        return code;
    }
    return 0;
}
