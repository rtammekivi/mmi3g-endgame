/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

struct DecoderHyp {
    int f0;
    int f4;
    int f8[3];
};

struct DecoderHyps {
    int f0[73];
    struct DecoderHyp *now;
    struct DecoderHyp *last;
};

void Decoder_ResetHyps(struct DecoderHyps *decoder)
{
    struct DecoderHyp *now = decoder->now;
    struct DecoderHyp *last = decoder->last;
    unsigned int i;

    for (i = 0; i < 16; i++) {
        last[i].f0 = -1;
        last[i].f4 = -1;
        now[i].f0 = -1;
        now[i].f4 = -1;
    }
}
