/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

struct Decoder *Decoder_Create(struct DecoderInfo *info) __asm__("FUN_0810da0c");

struct Decoder *Decoder_Create(struct DecoderInfo *info)
{
    struct Decoder *decoder;
    int i;
    int count;
    int f;

    decoder = internStarRec_PAL_calloc(1, sizeof(struct Decoder));
    if (decoder != 0) {
        decoder->f292 = internStarRec_PAL_calloc(16, 20);
        decoder->f296 = internStarRec_PAL_calloc(16, 20);
        if (decoder->f292 == 0 || decoder->f296 == 0) {
            Decoder_Free(&decoder);
        } else {
            decoder->f0[0] = info->id + 0x188f;
            StarRec_PAL_memcpy(&decoder->f0[26], info->f4, 100);
            decoder->f188[4] = info->f104[0];
            count = info->count;
            decoder->f188[5] = info->f104[1];
            f = info->f104[2];
            decoder->f236[3] = count;
            decoder->f188[6] = f;
            decoder->states = (int *)info->states;
            decoder->f260[0] = info->f124[0];
            decoder->f260[1] = info->f124[1];
            decoder->arcs = (int *)info->f124[2];
            decoder->f272 = info->f124[3];
            decoder->words = (int *)info->f124[4];
            decoder->f280[0] = info->f124[5];
            decoder->f280[1] = info->f124[6];
            decoder->f288 = (void *)info->f124[7];
            decoder->f304[0] = info->f156[0];
            decoder->f304[1] = info->f156[1];
            decoder->f304[2] = info->f156[2];
            decoder->f256 = internStarRec_PAL_calloc(decoder->f236[3], 1);
            if (decoder->f256 == 0) {
                Decoder_Free(&decoder);
            } else {
                StarRec_PAL_memset(decoder->f256, 0, decoder->f236[3]);
                for (i = 0; i < decoder->f236[3]; i++) {
                    if (((struct DecoderState *)decoder->states)[i].first < -1) {
                        ((char *)decoder->f256)[i] = 1;
                        ((struct DecoderState *)decoder->states)[i].first =
                            ~((struct DecoderState *)decoder->states)[i].first;
                    }
                }
            }
        }
    }
    return decoder;
}
