typedef struct Lowpass {
    short *state;
    float *coef;
} Lowpass;

void lowpass_run(Lowpass *h, short *x, unsigned int n, unsigned int step) __asm__("FUN_00025e58");
void lowpass_run(Lowpass *h, short *x, unsigned int n, unsigned int step)
{
    unsigned int stages;
    unsigned int last;
    unsigned int i;
    unsigned int k;

    if (h == 0 || h->coef == 0)
        return;
    stages = h->coef[0];
    if (stages - 1 <= 2 && step != 0) {
        last = n + step - 1;
        for (i = 0; i < stages; i++) {
            float *c = &h->coef[i * 5 + 1];
            short *s = &h->state[i * 4];
            float y;

            if (step == 1) {
                k = n;
                y = c[0] * x[k] + c[1] * s[0] + c[2] * s[1] - c[3] * s[2] - c[4] * s[3];
                s[1] = s[0];
                s[0] = x[k];
                if (y > 32767.0f)
                    x[k] = 32767;
                else if (y < -32768.0f)
                    x[k] = -32768;
                else
                    x[k] = y;
                s[3] = s[2];
                s[2] = x[k];
            } else {
                for (k = n; k <= n + 1; k++) {
                    y = c[0] * x[k] + c[1] * s[0] + c[2] * s[1] - c[3] * s[2] - c[4] * s[3];
                    s[1] = s[0];
                    s[0] = x[k];
                    if (y > 32767.0f)
                        x[k] = 32767;
                    else if (y < -32768.0f)
                        x[k] = -32768;
                    else
                        x[k] = y;
                    s[3] = s[2];
                    s[2] = x[k];
                }
                for (k = n + 2; k <= last; k++) {
                    y = c[0] * x[k] + c[1] * s[0] + c[2] * s[1] - c[3] * x[k - 1] - c[4] * x[k - 2];
                    s[1] = s[0];
                    s[0] = x[k];
                    if (y > 32767.0f)
                        x[k] = 32767;
                    else if (y < -32768.0f)
                        x[k] = -32768;
                    else
                        x[k] = y;
                }
                s[3] = x[last - 1];
                s[2] = x[last];
            }
        }
    }
}
