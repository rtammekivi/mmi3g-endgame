typedef struct {
    char pad0[32];
    float f20;
    char pad24[24];
    float f3c;
    float f40;
    float f44;
    float f48;
    float f4c;
    float f50;
} Adapt;

void clamp_adapt(Adapt *o)
{
    float s;
    float v;

    s = o->f20;
    if (o->f40 != 0.0f) {
        v = o->f3c + o->f40 * s;
        o->f44 = v < 300.0f ? 300.0f : v > 4000.0f ? 4000.0f : v;
    }
    if (o->f4c != 0.0f) {
        v = o->f48 + o->f4c * s;
        o->f50 = v < 100.0f ? 100.0f : v > 3000.0f ? 3000.0f : v;
    }
}
