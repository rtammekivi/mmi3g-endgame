struct sr_info {
    int w[280];
};

struct sr_pad {
    int type;
    char *name;
    int f8;
    int fc;
    struct sr_info info;
};

int stream_reader_pad_getinfo(struct sr_pad *p, struct sr_info *info, int *done)
{
    if (*done)
        return 0;
    *done = 1;
    *info = p->info;
    return 100;
}

int stream_reader_pad_nop(void)
{
    return 100;
}

int stream_reader_pad_setinfo(struct sr_pad *p, struct sr_info *info)
{
    if (p == 0 || info == 0)
        return 22;
    if ((p->fc & 1) == 0)
        return 0xfae;
    if (p->fc & 8)
        return 0xfb0;
    p->info = *info;
    p->fc |= 8;
    return 0;
}
