extern double _Log(double x, int n);

float db_to_gain(short a, float b)
{
    float t = a * 0.0005f * 2.3025851f * (0.001f * b);

    return t * (0.5f * t + 1.0f) + 1.0f;
}

short gain_to_db(float b, float a)
{
    float v = (float)_Log(b, 0) * 0.4342945f / (0.001f * a) * 2000.0f;

    if (v < 0.0f)
        return (int)(v - 0.5f);
    return (int)(v + 0.5f);
}
