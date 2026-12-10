extern double _Log(double x, int n);

short level_db(float a, float b)
{
    short r;
    float num = -0.001f * b;
    float den = (float)_Log(1.0f - a, 0);
    float y = num / den;
    float v = (float)_Log(y, 0) * 0.4342945f * 100.0f;

    if (v < 0.0f)
        r = (int)(v - 0.5f);
    else
        r = (int)(v + 0.5f);
    return r;
}
