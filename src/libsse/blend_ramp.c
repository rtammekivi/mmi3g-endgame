void blend_ramp(const int start, const int end, const float *const a, const float *const b, float *const dst,
    const int whole, const float gain0, const float gain1, const float lo, const float hi, const float pull,
    const float step)
{
    int i;
    float offset = 0.0f;
    float x, y, rest, t;

    x = (float)(end - start) * step + offset;
    if (whole == 0)
        x = (float)(end - start - 1) * step + 0.5f;
    for (i = start; i < end; i++) {
        y = 1.0f > x ? x : 1.0f;
        x -= step;
        rest = 1.0f - y;
        t = y * gain0 + rest * gain1;
        dst[i] = t;
        if (a[i] < b[i])
            dst[i] = -t;
        if (lo > b[i] && hi > dst[i])
            dst[i] += (hi - dst[i]) * pull;
    }
}
