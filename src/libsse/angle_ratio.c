#define ABS(x) ((x) > 0.0f ? (x) : -(x))

float angle_ratio(const float y, const float x)
{
    const float a = ABS(y) + 1.0e-10f;
    float r;

    if (x >= 0.0f)
        r = 0.7853982f - (x - a) / (x + a) * 0.7853982f;
    else
        r = 2.3561945f - (x + a) / (a - x) * 0.7853982f;
    if (y < 0.0f)
        r = -r;
    return r;
}
