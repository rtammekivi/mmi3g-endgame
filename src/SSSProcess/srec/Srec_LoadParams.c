/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

struct SseConfig {
    short f0[5];
    int f12[21];
    int f96;
    int f100;
    int f104;
    int f108[11];
};

struct PartInfo {
    int f0;
    int size;
    int f8;
    int f12;
};

struct MeanInfo {
    int f0;
    int f4;
    int f8;
    int f12;
};

struct VoicesInfo {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28;
    int f32;
    int f36;
    struct SrecRange f40;
    int f48;
    int f52;
    int f56;
};

void *ident_init(int size);
int ident_get(void *ident, const char *name, void *value, int *size);
unsigned int StarRec_PAL_strlen(const char *text);
char *StarRec_PAL_strcpy(char *to, const char *from);
char *StarRec_PAL_strcat(char *to, const char *from);
void *StarRec_PAL_memset(void *to, int value, unsigned int size);
void StarRec_PAL_UnmapFile(void **file, int *size);
void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void Srec_006(struct Srec *srec) __asm__("FUN_080b3718");
int Srec_009(void **file, const char *name, int *size, void **data) __asm__("FUN_080b3a30");
int HwDsr_ReadBrdFile(void *data, const char *name, void *ident, struct Srec *srec) __asm__("FUN_080fe7d4");
int Srec_GetMelParams(void *ident, int *rate, int *high, int *order, int *flag4, int *flag0,
                      int *flag8) __asm__("FUN_080c0068");
void DsrPhase_2550(struct SrecPcm **pcm) __asm__("FUN_0810cfac");
int DataBuf_Alloc(int size, struct SrecPcm **out) __asm__("FUN_0810cfdc");
int sseInit(struct SseConfig *config, void **sse, struct SrecSignal **signal);
int Analysis_Create(int size, int *analysis, struct SrecFeature **features) __asm__("FUN_0810d0fc");
int Feat_Create(void **f204, void **f208, int rate, int size, int high) __asm__("FUN_0810eba4");
int RpsTable_Create(struct SrecFrame **table, void *info) __asm__("FUN_0810e6e0");
int DsrPhase_2582(void *f204) __asm__("FUN_0810e7ec");
int seg_Init(struct Segmenter **seg, int count, unsigned int blockSize, int blocks) __asm__("FUN_080b2520");
int PartModel_Create(struct SrecPhase **phase, int **map, struct PartInfo *info) __asm__("FUN_0810b19c");
int NoiseModel_Create(struct SrecMean **mean, int **extra, int size, int input) __asm__("FUN_0810c6f0");
int MeanBlock_Create(struct SrecTransform **transform, int **extra, struct MeanInfo *info) __asm__("FUN_0810d6dc");
int TtsData_Create(struct SrecVoices **voices, struct VoicesInfo *info) __asm__("FUN_080cbd60");
int Srec_LoadParams(struct Srec *srec, const char *name, int mapped, int mode) __asm__("FUN_080b3abc");

extern char s_0816113c[], s_08161150[], s_08161164[], s_081611b4[];
extern char s_08161124[];

extern char s_0816108c[], s_08161128[], s_08161138[], s_08161194[], s_081611e0[], s_081611ec[], s_081611f0[],
    s_08161204[], s_08161208[], s_08161238[], s_08161258[], s_08161278[];

int Srec_LoadParams(struct Srec *srec, const char *name, int mapped, int mode)
{
    int rate = 0;
    int high = 0;
    int flag4 = 0;
    int flag8 = 0;
    void *ident = srec->ident = ident_init(30);
    int result = 0;
    int error = 1;
    struct SrecParams *params = 0;

    if (!name || !StarRec_PAL_strlen(name)) {
        name = s_08161124;
    } else if (!mapped) {
        error = HwDsr_ReadBrdFile(0, name, ident, srec);
        params = srec->params;
    } else {
        void *file = 0;
        int size = 0;
        void *data = 0;

        if (!Srec_009(&file, name, &size, &data)) {
            error = HwDsr_ReadBrdFile(data, (const char *)size, ident, srec);
            params = srec->params;
            StarRec_PAL_UnmapFile(&file, &size);
        }
    }
    if (!params && !error)
        error = 6;
    if (error) {
        char *message = StarRec_PAL_strcat(
            StarRec_PAL_strcat(StarRec_PAL_strcpy(srec->message, s_08161128), name), s_08161138);

        switch (error) {
        case 1:
            StarRec_PAL_strcat(message, s_0816113c);
            result = 8;
            break;
        case 2:
            StarRec_PAL_strcat(message, s_08161150);
            result = 8;
            break;
        case 4:
            StarRec_PAL_strcat(message, s_0816108c);
            result = 9;
            break;
        case 7:
            StarRec_PAL_strcat(message, s_08161164);
            result = 8;
            break;
        case 6:
            StarRec_PAL_strcat(message, s_08161194);
            result = 8;
            break;
        case 9:
            StarRec_PAL_strcat(message, s_081611b4);
            result = 8;
            break;
        default:
            StarRec_PAL_strcat(message, s_081611e0);
            result = 21;
        }
    }
    if (!result) {
        int size;

        if (ident_get(srec->ident, s_081611ec, &srec->charset, &size)) {
            StarRec_PAL_strcpy(srec->message, s_081611f0);
            result = 21;
        }
    }
    if (!result) {
        int flag0;
        int size;
        int failed;

        failed = ident_get(srec->ident, s_08161204, &srec->f556[0], &size);
        srec->f556[1] = !failed;
        failed = Srec_GetMelParams(srec->ident, &rate, &srec->frameSize, &high, &flag4, &flag0, &flag8);
        if (failed) {
            StarRec_PAL_strcpy(srec->message, s_08161208);
            result = 21;
        }
    }
    if (!result) {
        struct SrecSession *session = &srec->session;
        int failed;

        if (session->pcm)
            DsrPhase_2550(&session->pcm);
        failed = DataBuf_Alloc(srec->frameSize * 32 + 2, &session->pcm);
        srec->f16 = 256;
        session->rest = 0;
        session->buffer = internStarRec_PAL_calloc(srec->frameSize, sizeof(short));
        session->rest2 = 0;
        session->buffer2 = internStarRec_PAL_calloc(srec->frameSize, sizeof(short));
        if (failed || !session->buffer2 || !session->buffer) {
            StarRec_PAL_strcpy(srec->message, s_0816108c);
            result = 9;
        }
    }
    if (!result) {
        struct SseConfig config;

        if (mode == 2) {
            if (flag8)
                mode = 1;
            else
                mode = 0;
        }
        StarRec_PAL_memset(&config, 0, sizeof(config));
        config.f0[0] = 1;
        config.f0[1] = 1;
        config.f0[2] = 0;
        config.f0[3] = rate;
        config.f0[4] = srec->frameSize;
        config.f12[0] = 1;
        config.f12[1] = 1;
        config.f12[2] = mode == 1 ? 2 : 1;
        config.f12[3] = 1;
        config.f12[4] = 1;
        config.f12[5] = 3;
        config.f12[6] = 1;
        config.f12[7] = 2;
        config.f12[8] = 1;
        config.f12[9] = 1;
        config.f12[10] = 1;
        config.f12[11] = 2;
        config.f12[12] = 1;
        config.f12[13] = 1;
        config.f12[14] = 1;
        config.f12[15] = 2;
        config.f12[16] = 1;
        config.f12[17] = 2;
        config.f12[18] = 1;
        config.f12[19] = 1;
        config.f100 = 0;
        config.f104 = 0;
        config.f12[20] = 2;
        config.f96 = 2;
        switch (sseInit(&config, &srec->sse, &srec->signal)) {
        case 0:
            break;
        case 256:
            StarRec_PAL_strcpy(srec->message, s_0816108c);
            result = 9;
            break;
        default:
            StarRec_PAL_strcpy(srec->message, s_08161238);
            result = 21;
        }
    }
    if (!result) {
        switch (Analysis_Create(srec->frameSize, &srec->f196, &srec->features)) {
        case 0:
            break;
        case 1:
            StarRec_PAL_strcpy(srec->message, s_08161258);
            result = 9;
            break;
        default:
            StarRec_PAL_strcpy(srec->message, s_08161278);
            result = 21;
        }
    }
    if (!result) {
        struct SrecParams *mel;
        int failed;
        int kind;
        struct PartInfo part;
        struct MeanInfo mean;
        struct VoicesInfo voices;

        failed = Feat_Create(&srec->f204, &srec->f208, rate, srec->f16, high);
        mel = params;
        if (!failed)
            failed = RpsTable_Create(&srec->f212, srec->f204);
        if (!failed)
            failed = seg_Init(&srec->search, 500, DsrPhase_2582(srec->f204) * sizeof(int), srec->nframes);
        if (!failed) {
            srec->search->step = (srec->frameSize * 1000 + rate / 2) / rate;
            srec->search->speechLimit = srec->search->step * 2 + 1;
            srec->search->ringSize = srec->search->levelLimit / srec->search->step;
        }
        if (!failed) {
            part.size = mel->f4 - 1;
            part.f0 = high;
            part.f8 = params->f96;
            kind = 2;
            part.f12 = kind == 1 ? 1 : params->f100;
            failed = PartModel_Create(&srec->phase, &srec->f224, &part);
        }
        if (!failed) {
            if (srec->phase)
                params->f96 = srec->phase->f8;
            else
                params->f96 = 0;
        }
        if (!failed)
            failed = NoiseModel_Create(&srec->mean, &srec->f232, mel->f4 - 1, params->f32);
        if (!failed) {
            mean.f0 = mel->f4;
            mean.f4 = mel->f8;
            mean.f8 = mel->f12;
            mean.f12 = params->f60;
            failed = MeanBlock_Create(&srec->transform, &srec->f240, &mean);
        }
        if (!failed) {
            voices.f16 = mel->f24;
            voices.f0 = mel->f16;
            voices.f8 = mel->f12;
            voices.f12 = mel->f20;
            voices.f4 = mel->f28;
            voices.f52 = params->f76;
            voices.f56 = params->f80;
            voices.f40 = params->f64;
            voices.f20 = params->f40;
            voices.f24 = params->f36;
            voices.f32 = params->f48;
            voices.f28 = params->f44;
            voices.f36 = params->f52;
            voices.f48 = params->f72;
            failed = TtsData_Create(&srec->voices, &voices);
        }
        if (failed) {
            StarRec_PAL_strcpy(srec->message, s_0816108c);
            result = 9;
        }
    }
    if (result)
        Srec_006(srec);
    else
        result = 0;
    return result;
}
