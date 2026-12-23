void gate_curve(const float peak, float *const upper, const float low, unsigned short *const hold,
    const unsigned short holdMax, const float high, float *const lower, const float limit, const float level,
    const float power, float *const active, unsigned short *const count, const unsigned short countMax,
    const unsigned frames)
{
    float t;

    if (level > limit) {
        if (*count < countMax) {
            *active = 0.0f;
            *count = *count + 1;
        } else
            *active = 0.1f;
    } else {
        *active = 1.0f;
        *count = 0;
    }
    if (peak > level) {
        if (*hold != 0) {
            *upper = 0.0f;
            --*hold;
        } else {
            t = (peak - level) / (peak - 1.0f);
            *upper = t;
            if (t > 1.0f)
                *upper = 1.0f;
        }
    } else {
        *upper = 0.0f;
        if (level > peak + 1.0f)
            *hold = holdMax;
    }
    if (power > 10.0f) {
        if (high > level) {
            if (low > level)
                *lower = 0.0f;
            else
                *lower = (level - low) * (level - low) / ((high - low) * (high - low));
        } else
            *lower = 1.0f;
    } else
        *lower = 0.0f;
    if (frames <= 29) {
        *active = 1.0f;
        *upper = 3.0f;
        *lower = 0.0f;
    }
}
