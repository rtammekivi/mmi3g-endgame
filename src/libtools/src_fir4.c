typedef struct SrcFir {
    float *tab;
    unsigned int len;
    int rate_in;
    int rate_out;
    unsigned int size;
    unsigned int taps;
    float *data;
} SrcFir;

extern void *StarRec_PAL_memmove(void *d, const void *s, unsigned int n);

static inline int clip(float v)
{
    return v < -32767.0f ? -32767 : v > 32767.0f ? 32767 : (int)v;
}

int src_fir4(SrcFir *f, short *in, unsigned int n, short *out, unsigned int room, unsigned int *done) __asm__("FUN_000259cc");
int src_fir4(SrcFir *f, short *in, unsigned int n, short *out, unsigned int room, unsigned int *done)
{
    int rc = 0;
    unsigned int i;
    unsigned int j;
    float *tab;
    float *p;

    if (room < n * 4)
        rc = 1;
    if (rc == 0 && n != 0) {
        tab = f->tab;
        p = f->data + f->taps;
        for (i = 0; i < n; i++)
            *p++ = *in++;
        for (i = 0; i < n; i++) {
            float s0 = 0.0f;
            float s1 = 0.0f;
            float s2 = 0.0f;
            float s3 = 0.0f;
            float *d = &f->data[f->taps + i];

            for (j = 0; j < f->len; ) {
                float x = *d--;

                s0 += tab[j++] * x;
                s1 += tab[j++] * x;
                s2 += tab[j++] * x;
                s3 += x * tab[j++];
            }
            out[i * 4] = clip(s0 * 4.0f);
            out[i * 4 + 1] = clip(s1 * 4.0f);
            out[i * 4 + 2] = clip(s2 * 4.0f);
            out[i * 4 + 3] = clip(s3 * 4.0f);
        }
        StarRec_PAL_memmove(f->data, f->data + n, f->taps * 4);
        *done = n * 4;
    }
    return rc;
}
