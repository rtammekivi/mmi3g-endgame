/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

struct WordScores;

struct TtsRange {
    int f0;
    int f4;
};

struct TtsInfo {
    int count;
    int first;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28;
    int f32;
    int f36;
    struct TtsRange f40;
    int f48;
    void *f52;
    int f56;
};

struct TtsRest {
    int f0;
    char *f4;
    char *f8;
    int f12;
    int f16;
    char *f20;
    char *f24;
};

struct TtsTables {
    int count;
    int first;
    int f8;
    int f12;
    int scores;
    int f20;
    int f24;
    int f28;
    int f32;
    int f36;
    int f40;
    int f44;
    int f48;
    int f52;
    struct TtsRange f56;
    int f64;
    int f68;
    void *f72;
    int f76;
    int f80;
    void *f84;
    void *f88;
    void *f92;
    void *f96;
    int f100;
    void *f104;
    int f108[4];
    struct Voice *voices;
    int f128;
    void *f132;
    void *f136;
    void *f140;
    void *f144;
    int f148[2];
    struct TtsRest rest;
    struct WordScores *words;
};

int IntLog2(int value) __asm__("FUN_0810e410");
int WordScores_Create(struct WordScores **handle) __asm__("FUN_080cbbf8");
int TtsData_Free(struct TtsTables **handle) __asm__("FUN_080cbca8");
int TtsData_Create(struct TtsTables **out, struct TtsInfo *info) __asm__("FUN_080cbd60");

int TtsData_Create(struct TtsTables **out, struct TtsInfo *info)
{
    struct TtsTables *data = internStarRec_PAL_calloc(1, sizeof(struct TtsTables));
    struct TtsRest *rest;
    char *p;
    int size;

    if (data == 0)
        return 0xa810;
    rest = &data->rest;
    *out = 0;
    data->f96 = 0;
    data->f104 = 0;
    data->f92 = 0;
    data->f84 = 0;
    data->f88 = 0;
    data->count = info->count;
    data->f12 = info->f12;
    data->f8 = info->f8;
    data->f20 = info->f16;
    data->first = info->first;
    data->f28 = info->f20;
    data->f32 = info->f24;
    data->f44 = info->f32;
    data->f56 = info->f40;
    data->f72 = info->f52;
    data->f76 = info->f56;
    data->f36 = info->f28;
    data->f40 = IntLog2(info->f28);
    if (data->first < data->count) {
        data->f48 = info->f36;
        data->f52 = IntLog2(info->f36);
        data->f64 = info->f48;
        data->f68 = IntLog2(info->f48);
        if (data->f40 != 15 || data->f52 != 6) {
            TtsData_Free(&data);
            return 0x2882;
        }
    } else {
        data->f48 = data->f64 = info->f48;
        data->f52 = data->f68 = IntLog2(info->f48);
        if (data->f40 != 15) {
            TtsData_Free(&data);
            return 0x2882;
        }
    }
    data->scores = 0;
    rest->f0 = 0;
    rest->f16 = 0;
    rest->f8 = 0;
    rest->f4 = 0;
    rest->f24 = 0;
    rest->f20 = 0;
    data->f140 = internStarRec_PAL_calloc(data->count, 4);
    if (data->f140 == 0) {
        TtsData_Free(&data);
        return 0xa810;
    }
    data->f144 = internStarRec_PAL_calloc(data->count, 4);
    if (data->f144 == 0) {
        TtsData_Free(&data);
        return 0xa810;
    }
    data->f132 = internStarRec_PAL_calloc(data->count + 1, 2);
    if (data->f132 == 0) {
        TtsData_Free(&data);
        return 0xa810;
    }
    data->f136 = internStarRec_PAL_calloc(data->count + 1, 2);
    if (data->f136 == 0) {
        TtsData_Free(&data);
        return 0xa810;
    }
    p = internStarRec_PAL_calloc(10, 12);
    rest->f8 = p;
    if (p == 0) {
        TtsData_Free(&data);
        return 0xa810;
    }
    p += 40;
    rest->f24 = p;
    p += 40;
    rest->f4 = p;
    p += 20;
    rest->f20 = p;
    WordScores_Create(&data->words);
    size = data->f8 * (data->f8 + 1) / 2;
    if (data->first == data->count)
        size += data->f8;
    data->scores = (int)internStarRec_PAL_calloc(size, 2);
    if (data->scores == 0) {
        TtsData_Free(&data);
        return 0xa810;
    }
    *out = data;
    return 0;
}
