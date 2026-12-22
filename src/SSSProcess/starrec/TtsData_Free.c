/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

struct TtsRest {
    int f0[2];
    void *f8;
    int f12[4];
};

struct TtsTables {
    int f0[4];
    void *f16;
    int f20[26];
    struct Voice *voices;
    int f128;
    void *f132;
    void *f136;
    void *f140;
    void *f144;
    int f148[2];
    struct TtsRest rest;
    struct Voice *f184;
};

void TtsUtil_1770(void *data) __asm__("FUN_080cbc64");
int TtsData_Free(struct TtsTables **handle) __asm__("FUN_080cbca8");

int TtsData_Free(struct TtsTables **handle)
{
    struct TtsTables *data = 0;
    struct Voice *next;
    struct Voice *voice;
    struct Voice **link;
    struct TtsRest *rest;

    if (handle != 0)
        data = *handle;
    if (data == 0)
        return 0;
    LIST_FREE(data->f16);
    LIST_FREE(data->f132);
    LIST_FREE(data->f136);
    LIST_FREE(data->f140);
    LIST_FREE(data->f144);
    next = data->voices;
    if (next != 0) {
        next = next->next;
        link = &data->voices;
        for (;;) {
            Voice_Free(link);
            if (next == 0)
                break;
            voice = next;
            link = &voice;
            next = next->next;
        }
    }
    rest = &data->rest;
    LIST_FREE(rest->f8);
    Voice_FreeData(&data->f184);
    TtsUtil_1770(data);
    internStarRec_PAL_free(data);
    data = 0;
    *handle = data;
    return 0;
}
