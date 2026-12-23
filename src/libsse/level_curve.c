extern float level_exp(float x);

float level_curve(short n, float x)
{
    float r = level_exp((float)n * 20.0f);
    float u;

    if (x > 200.0f * r) {
        u = (x + x) / (2.3025851f * r);
        return 1.0f - level_exp(-u);
    }
    u = 0.001f * x / r;
    return (1.0f - u * 0.5f) * u;
}
