typedef struct {
    float (*state)[4];
    short count;
} Biquad;

#define AUDIBLE(t) ((t) > 0.0f ? (t) > 1.0e-10f : (t) < -1.0e-10f)

void biquad(const Biquad *const s, const float *const coef, float *const x, const int n)
{
    int i, j, stages;
    const float *c;
    float *z;
    float t;

    if (coef != 0 && n > 0) {
        stages = (int)coef[0];
        c = coef + 1;
        if (stages > 0 && stages <= s->count) {
            z = s->state[0];
            for (i = 0; i < stages; i++) {
                if (n == 1) {
                    t = c[0] * x[0] + c[1] * z[0] + c[2] * z[1] - c[3] * z[2] - c[4] * z[3];
                    z[1] = z[0];
                    z[0] = x[0];
                    if (AUDIBLE(t))
                        x[0] = t;
                    else
                        x[0] = 0.0f;
                    z[3] = z[2];
                    z[2] = x[0];
                } else {
                    for (j = 0; j < 2; j++) {
                        t = c[0] * x[j] + c[1] * z[0] + c[2] * z[1] - c[3] * z[2] - c[4] * z[3];
                        z[1] = z[0];
                        z[0] = x[j];
                        if (AUDIBLE(t))
                            x[j] = t;
                        else
                            x[j] = 0.0f;
                        z[3] = z[2];
                        z[2] = x[j];
                    }
                    for (; j < n; j++) {
                        t = c[0] * x[j] + c[1] * z[0] + c[2] * z[1] - c[3] * x[j - 1] - c[4] * x[j - 2];
                        z[1] = z[0];
                        z[0] = x[j];
                        if (AUDIBLE(t))
                            x[j] = t;
                        else
                            x[j] = 0.0f;
                    }
                    z[3] = x[n - 2];
                    z[2] = x[n - 1];
                }
                z += 4;
                c += 5;
            }
        }
    }
}
