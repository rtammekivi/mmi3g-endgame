short float_to_short(float x)
{
    short r;

    if (x >= 0.0f) {
        if (x < 32767.0f)
            r = (int)(x + 0.5f);
        else
            return 32767;
    } else {
        if (x > -32768.0f)
            r = (int)(x - 0.5f);
        else
            return -32768;
    }
    return r;
}

int float_to_int(float x)
{
    if (x >= 0.0f) {
        if (x < 2147483648.0f)
            return (int)(x + 0.5f);
        return 0x7fffffff;
    }
    if (x > -2147483648.0f)
        return (int)(x - 0.5f);
    return 0x80000000;
}
