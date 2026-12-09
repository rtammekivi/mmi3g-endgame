extern float fn_2482c(float x) __asm__("FUN_0002482c");

float level_curve(short n, float x)
{
    float r = fn_2482c((float)n * 20.0f);
    float u;

    if (x > 200.0f * r) {
        u = (x + x) / (2.3025851f * r);
        return 1.0f - fn_2482c(-u);
    }
    u = 0.001f * x / r;
    return (1.0f - u * 0.5f) * u;
}
