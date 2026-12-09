typedef struct {
    int f0;
    int f4;
    short f8;
    short f10;
} Stats;

void range_stats(short *p, int n, short thr, short *count_out, Stats *s)
{
    int count = 0;
    int min = p[0];
    int max = p[0];

    while (n > 0) {
        int v = *p++;
        if ((v < -thr) | (v > thr))
            count++;
        if (v > max)
            max = v;
        else if (v < min)
            min = v;
        n--;
    }
    if (s->f8 < max)
        s->f8 = max;
    if (s->f10 > min)
        s->f10 = min;
    *count_out = count;
    s->f4 += count;
    s->f0++;
}
