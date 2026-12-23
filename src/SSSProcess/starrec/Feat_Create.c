/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

struct RpsWork {
    float *window;
    float *f4;
    float *f8;
    int half;
    int nbuffers;
    int f20;
    float f24;
    int step;
    int length;
    float *f36;
    float *f40;
    float *f44;
};

struct RpsState {
    int rate;
    int size;
    int order;
    float *f12;
    float *f16;
    float *buffer;
    struct RpsWork *work;
};

struct RpsExtra {
    float *values;
    int f4;
};

void *internStarRec_PAL_calloc(int count, int size);
void RpsState_Free(struct RpsState **handle, struct RpsExtra **extra) __asm__("FUN_0810e440");
int Feat_Init(struct RpsState *state, float low) __asm__("FUN_0810e820");
int Feat_Create(struct RpsState **handle, struct RpsExtra **extra, int rate, int size, int order)
    __asm__("FUN_0810eba4");

int Feat_Create(struct RpsState **handle, struct RpsExtra **extra, int rate, int size, int order)
{
    struct RpsState *state;
    struct RpsExtra *values;
    int err = 42000;
    struct RpsWork *work;
    int half;

    state = internStarRec_PAL_calloc(1, sizeof(*state));
    values = internStarRec_PAL_calloc(1, sizeof(*values));
    if (state != 0) {
        state->rate = rate;
        state->work = internStarRec_PAL_calloc(1, sizeof(*work));
        if (state->work != 0) {
            work = state->work;
            work->length = rate * 24 / 50;
            work->step = rate * 3 / 10;
            work->f24 = 0.0f;
            switch (rate) {
            case 8000:
                work->nbuffers = 3;
                work->f20 = 1;
                state->size = size;
                state->order = order;
                break;
            case 11025:
            case 12000:
            case 16000:
                work->nbuffers = 2;
                work->f20 = 1;
                state->size = size;
                state->order = order;
                break;
            default:
                work->f20 = 0;
                work->nbuffers = 2;
                size = 256;
                state->size = 256;
                state->order = 18;
                order = 18;
                break;
            }
            if (size > 1 && order > 0) {
                half = size / 2;
                int nbuffers = state->work->nbuffers * (order - 1);

                work->half = half - 1;
                state->buffer = internStarRec_PAL_calloc(nbuffers * 2 + half + 1, 4);
                state->f12 = internStarRec_PAL_calloc(order, 4);
                state->f16 = internStarRec_PAL_calloc(order, 4);
                work->window = internStarRec_PAL_calloc(half, 4);
                work->f8 = internStarRec_PAL_calloc(order, 4);
                work->f4 = internStarRec_PAL_calloc(order, 4);
                work->f36 = internStarRec_PAL_calloc(order, 4);
                work->f40 = internStarRec_PAL_calloc(order, 4);
                work->f44 = internStarRec_PAL_calloc(order, 4);
                if (state->buffer != 0 && state->f12 != 0 && state->f16 != 0 && work->window != 0 && work->f8 != 0
                    && work->f4 != 0 && work->f36 != 0 && work->f40 != 0 && work->f44 != 0)
                    err = Feat_Init(state, 1.0f);
            }
        }
    }
    if (err == 0) {
        err = 42000;
        if (values != 0) {
            values->values = internStarRec_PAL_calloc(order + 1, 4);
            if (values->values != 0)
                err = 0;
        }
    }
    if (err != 0)
        RpsState_Free(&state, &values);
    *handle = state;
    *extra = values;
    return err;
}
