typedef struct {
    float f0, base, f8, depth, curve, scale;
} Rolloff;

float rolloff_gain(const Rolloff *r, float freq)
{
    float ratio = freq * r->scale;
    float curve = r->curve;

    return r->base + r->depth / (1.0f + ratio * ratio * curve);
}
