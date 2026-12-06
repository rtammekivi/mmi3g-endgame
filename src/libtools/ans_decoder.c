#include <stddef.h>

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void internStarRec_PAL_free(void *ptr);

typedef struct ANSTables {
    int *count;
    int *freq;
    unsigned int *mask;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28;
} ANSTables;

typedef struct ANSDecoder {
    unsigned char *in;
    unsigned char *inPos;
    unsigned short *out;
    unsigned short *outPos;
    int outSize;
    int f20;
    int f24;
    int f28;
    int symbols;
    int reserved;
    int f40;
    int f44;
    int f48;
    int f52;
    int f56;
    int *freq;
    ANSTables t;
} ANSDecoder;

int StarRec_ANS_Decoder_DeInit(ANSDecoder **handle)
{
    int ret = 0;
    ANSDecoder *d = NULL;

    if (handle == NULL || *handle == NULL) {
        ret = 1;
    } else {
        d = *handle;
        if (d->t.freq != NULL) {
            internStarRec_PAL_free(d->t.freq);
            d->t.freq = NULL;
        }
        if (d->t.count != NULL) {
            internStarRec_PAL_free(d->t.count);
            d->t.count = NULL;
        }
        if (d->t.mask != NULL) {
            internStarRec_PAL_free(d->t.mask);
            d->t.mask = NULL;
        }
        if (d->inPos != NULL) {
            internStarRec_PAL_free(d->inPos);
            d->inPos = NULL;
        }
        if (d->out != NULL) {
            internStarRec_PAL_free(d->out);
            d->out = NULL;
        }
        internStarRec_PAL_free(d);
        *handle = NULL;
    }
    return ret;
}

int StarRec_ANS_Decoder_Init(ANSDecoder **handle)
{
    ANSDecoder *d = NULL;
    unsigned int mask = 0;
    int ret = 0;
    int i;

    if (handle == NULL || *handle != NULL) {
        ret = 1;
    } else if ((d = internStarRec_PAL_calloc(1, sizeof(ANSDecoder))) == NULL) {
        ret = 2;
    } else {
    d->t.f24 = 1;
    d->symbols = 0x100;
    d->t.count = NULL;
    d->t.freq = NULL;
    d->t.mask = NULL;
    d->t.f12 = 0;
    d->t.f16 = 0;
    d->t.f20 = 0;
    d->f52 = -1;
    d->reserved = 3;
    d->t.f28 = 0;
    d->in = NULL;
    d->inPos = NULL;
    d->out = NULL;
    d->outPos = NULL;
    d->freq = NULL;
    d->f20 = 0;
    d->f24 = 0;
    d->f28 = 0;
    d->f44 = 0;
    d->f48 = 0;
    d->f40 = 0;
    d->f56 = 0;
    d->outSize = 0x500;
    d->freq = internStarRec_PAL_calloc(d->symbols + 3, 4);
    if (d->freq == NULL) {
        ret = 2;
    } else {
        d->t.freq = d->freq;
        for (i = 0; i < d->reserved; i++)
            d->freq[i] = 0;
        d->freq += d->reserved;
        d->t.count = internStarRec_PAL_calloc(1, 4);
        if (d->t.count == NULL) {
            ret = 2;
        } else {
            *d->t.count = 0;
            d->t.mask = internStarRec_PAL_calloc(33, 4);
            if (d->t.mask == NULL) {
                ret = 2;
            } else {
                d->t.mask[0] = mask;
                for (i = 1; i <= 32; i++) {
                    mask = mask << 1 | 1;
                    d->t.mask[i] = mask;
                }
                d->in = internStarRec_PAL_calloc(d->symbols * 2, 1);
                if (d->in == NULL) {
                    ret = 2;
                } else {
                    d->inPos = d->in;
                    d->out = internStarRec_PAL_calloc(d->outSize, 2);
                    if (d->out == NULL)
                        ret = 2;
                    else
                        d->outPos = d->out;
                }
            }
        }
    }
    if (ret != 0) {
        if (StarRec_ANS_Decoder_DeInit(&d) != 0)
            ret = 3;
    } else {
        *handle = d;
        d = NULL;
    }
    }
    return ret;
}

int StarRec_ANS_Decoder_GetMaxInputDataBlockSize(ANSDecoder *d)
{
    int ret = 0;

    if (d != NULL)
        ret = 0x200;
    return ret;
}
