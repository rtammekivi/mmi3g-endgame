typedef struct Lowpass {
    short *state;
    float *coef;
} Lowpass;

extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
extern void free_pair_ptr(Lowpass **h) __asm__("FUN_00025b58");
extern float tan_series[6] __asm__("d_00081cb0");
extern float butterworth[] __asm__("d_00081cc8");

static inline void lowpass_design(float *c, float w, unsigned int n)
{
    float t;
    float x;
    float x2;
    float y;
    unsigned int i;

    w = w * 0.9f;
    t = 0.0f;
    if (n > 3)
        n = 3;
    x = w * 3.14159265f * 0.25f;
    x2 = x * x;
    for (i = 0; i < 6; i++) {
        t += tan_series[i] * x;
        x *= x2;
    }
    y = t * t;
    x = 4.0f * t;
    t = 1.0f - y;
    t = t * x / (y * (y - 6.0f) + 1.0f);
    *c++ = n;
    for (i = 0; i < n; i++) {
        float k = 2.0f * butterworth[(n - 1) * 3 + i];
        float a = (t + k) * t + 1.0f;
        float g = t * t;
        float b0 = g / a;
        float a1 = 2.0f * (g - 1.0f) / a;
        float a2 = ((t - k) * t + 1.0f) / a;

        *c++ = b0;
        *c++ = 2.0f * b0;
        *c++ = b0;
        *c++ = a1;
        *c++ = a2;
    }
}

int lowpass_create(Lowpass **out, unsigned int rin, unsigned int rout, unsigned int n) __asm__("FUN_00025bb4");
int lowpass_create(Lowpass **out, unsigned int rin, unsigned int rout, unsigned int n)
{
    Lowpass *h = 0;
    int rc = 0x10003;

    if (n - 1 <= 2 && rin != rout) {
        h = internStarRec_PAL_calloc(1, sizeof(Lowpass));
        if (h != 0) {
            h->state = internStarRec_PAL_calloc(n * 4, 2);
            h->coef = internStarRec_PAL_calloc(n * 5 + 1, 4);
            if (h->state != 0 && h->coef != 0) {
                float w;

                if (rin < rout)
                    w = (float)rin / (float)(rout * 2);
                else
                    w = (float)rout / (float)(rin * 2);
                lowpass_design(h->coef, w, n);
                rc = 0;
            }
        }
    }
    if (rc != 0)
        free_pair_ptr(&h);
    *out = h;
    return rc;
}
