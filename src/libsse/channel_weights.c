extern double sqrt(double);

typedef struct {
    float *power;
    float *noise;
    int f8[16];
} Channel;

void channel_weights(const float speed, int channels, int n, const Channel *ch, const float gain, const float ratio,
    float *const *weights, int *count)
{
    int i, j, ok;
    float s, t;
    float tmp[4];

    if (gain > 0.0f) {
        float k;

        k = speed * gain;
        *count = 0;
        for (i = 0; i < n; i++) {
            ok = 1;
            for (j = 0; j < channels; j++)
                if (ch[j].power[i] < ch[j].noise[i] * ratio)
                    ok = 0;
            if (ok == 1) {
                ++*count;
                s = 0.0f;
                for (j = 0; j < channels; j++) {
                    tmp[j] = (float)sqrt(ch[j].power[i]) / (ch[j].noise[i] + 1.0f);
                    s += tmp[j];
                }
                t = 1.0f / s;
                for (j = 0; j < channels; j++) {
                    tmp[j] *= t;
                    weights[j][i] += (tmp[j] - weights[j][i]) * k;
                }
            }
        }
    }
}
