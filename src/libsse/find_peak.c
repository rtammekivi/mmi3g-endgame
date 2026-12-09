int find_max(float *a, short start, short *out, short end, short step)
{
    *out = start;
    if (start == end)
        return 0;
    while (a[*out + step] > a[*out]) {
        *out += step;
        if (*out == end)
            return 0;
    }
    if (*out == start)
        return 0;
    return 1;
}

int find_min(float *a, short start, short *out, short end, short step)
{
    *out = start;
    if (start == end)
        return 0;
    while (!(a[*out + step] > a[*out])) {
        *out += step;
        if (*out == end)
            return 0;
    }
    if (*out == start)
        return 0;
    return 1;
}
