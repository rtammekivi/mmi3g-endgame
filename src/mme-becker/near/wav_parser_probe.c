struct wp_vt {
    int pad[2];
    int64_t (*peek)(void *, void *, int64_t);
};

struct wp_src {
    int pad;
    struct wp_vt *vt;
    void *ctrl;
    void *cookie;
};

struct wav_fmt {
    char id[4];
    int size;
    unsigned short format;
    short channels;
    int rate;
    int bps;
    short align;
    short bits;
};

struct wav_probe {
    char buf[0x400];
    struct wav_fmt fmt;
};

int wav_parser_probe(struct wp_src *src)
{
    struct wav_probe s;
    struct wav_fmt *fmt;
    int64_t n;
    char *p;
    int score;

    n = src->vt->peek(src->cookie, s.buf, 0x400);
    if (n <= 11 || memcmp(s.buf, "RIFF", 4) != 0 || memcmp(s.buf + 8, "WAVE", 4) != 0
        || (p = wav_find_chunk(s.buf + 12, n - 12, "fmt ", 24)) == NULL)
        return 0;
    fmt = &s.fmt;
    memcpy(fmt, p, 24);
    switch (fmt->format) {
    case 1:
    case 2:
    case 3:
    case 6:
    case 7:
    case 0x11:
    case 0x31:
        score = 80;
        break;
    default:
        score = 0;
        break;
    }
    return score;
}
