typedef struct {
    char pad0[64];
    struct {
        char pad0[16];
        int hold;
        float high;
        float highFloor;
        float low;
        float shrink;
        float decay;
    } gate;
} LeakParams;

void leak_adapt(const float *const floor, const float *const error, const float *const power, const float *const gain,
    const float down, const float step, const float corr, const float *target, const float *noise, const float *noiseFloor,
    float *leak, float *weight, const int *count, const int n, const LeakParams *o)
{
    int i;
    float x, y, z, u, t, r;

    if (*count <= o->gate.hold || corr > 0.9f) {
        const float high = o->gate.high, highFloor = o->gate.highFloor, low = o->gate.low;
        const float shrink = o->gate.shrink, decay = o->gate.decay;

        for (i = 0; i < n; i++) {
            x = power[i];
            y = floor[i];
            if (x > high * noise[i] || (x > low * noise[i] && y > noiseFloor[i] * highFloor)) {
                z = target[i];
                u = leak[i];
                t = gain[i] * z - u;
                r = z / (error[i] + 1.0e-20f);
                if (t < -1.0e-15f)
                    leak[i] += t * step;
                else if (t > 0.0f)
                    leak[i] *= down;
                r = r > 1.0f ? 1.0f : r;
                if (weight[i] > r)
                    weight[i] *= decay;
                else
                    weight[i] *= shrink;
            }
        }
    }
}
