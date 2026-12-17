void *memcpy(void *d, const void *s, unsigned n);
int nv_bt_read_some(void *fp, void *buf, unsigned size);
int sprintf(char *s, const char *fmt, ...);
void iom_dbg_line(const char *line, int len);

struct latm_bits {
    const unsigned char *p;
    unsigned pos;
    unsigned end;
    int over;
};

struct latm_asc {
    int aot;
    int rate;
    int chans;
};

struct latm_cfg {
    int version;
    int flt;
    unsigned frame_len;
    int other;
    unsigned other_bits;
    struct latm_asc asc;
};

static struct {
    int state;
    int rate;
    struct latm_cfg cfg;
    unsigned drops;
} latm;

enum { IN_CAP = 0x2000, AU_CAP = 0x10000 };

static struct {
    unsigned char in[IN_CAP];
    unsigned pos;
    unsigned end;
    unsigned char au[AU_CAP];
    unsigned have;
    unsigned body;
    unsigned skip;
    int mark;
    int unit;
} rd;

enum { LATM_NONE, LATM_INBAND, LATM_OOB };

static const int latm_rates[13] = {
    96000, 88200, 64000, 48000, 44100, 32000, 24000, 22050, 16000, 12000, 11025, 8000, 7350,
};

static void latm_log(const char *what, unsigned a, unsigned b)
{
    char line[96];
    iom_dbg_line(line, sprintf(line, "latm %s %u %u\n", what, a, b));
}

static void latm_drop(const char *why, unsigned a)
{
    latm.drops++;
    if (latm.drops <= 16 || latm.drops % 1000 == 0)
        latm_log(why, a, latm.drops);
}

static unsigned bits_get(struct latm_bits *b, int n)
{
    unsigned v = 0;
    while (n-- > 0) {
        if (b->pos >= b->end) {
            b->over = 1;
            return 0;
        }
        v = v << 1 | ((b->p[b->pos >> 3] >> (7 - (b->pos & 7))) & 1);
        b->pos++;
    }
    return v;
}

static unsigned latm_value(struct latm_bits *b)
{
    int n = bits_get(b, 2);
    unsigned v = 0;
    int i;
    for (i = 0; i <= n; i++)
        v = v << 8 | bits_get(b, 8);
    return v;
}

static int asc_aot(struct latm_bits *b)
{
    int aot = bits_get(b, 5);
    if (aot == 31)
        aot = 32 + bits_get(b, 6);
    return aot;
}

static int asc_rate(struct latm_bits *b)
{
    int i = bits_get(b, 4);
    if (i == 15)
        return bits_get(b, 24);
    return i < 13 ? latm_rates[i] : 0;
}

static int asc_parse(struct latm_bits *b, struct latm_asc *a)
{
    int ext;
    a->aot = asc_aot(b);
    a->rate = asc_rate(b);
    a->chans = bits_get(b, 4);
    if (a->aot == 5 || a->aot == 29) {
        asc_rate(b);
        a->aot = asc_aot(b);
        if (a->aot == 22)
            bits_get(b, 4);
    }
    switch (a->aot) {
    case 1: case 2: case 3: case 4: case 6: case 7:
    case 17: case 19: case 20: case 21: case 22: case 23:
        break;
    default:
        return -1;
    }
    bits_get(b, 1);
    if (bits_get(b, 1))
        bits_get(b, 14);
    ext = bits_get(b, 1);
    if (a->chans == 0)
        return -1;
    if (a->aot == 6 || a->aot == 20)
        bits_get(b, 3);
    if (ext) {
        if (a->aot == 22)
            bits_get(b, 16);
        if (a->aot == 17 || a->aot == 19 || a->aot == 20 || a->aot == 23)
            bits_get(b, 3);
        bits_get(b, 1);
    }
    if (a->aot >= 17 && a->aot != 18 && bits_get(b, 2) > 1)
        return -1;
    return b->over ? -1 : 0;
}

static int smc_parse(struct latm_bits *b, struct latm_cfg *c)
{
    int same_time, nsub, nprog, nlay;
    c->version = bits_get(b, 1);
    if (c->version && bits_get(b, 1)) {
        latm_drop("versionA", 1);
        return -1;
    }
    if (c->version)
        latm_value(b);
    same_time = bits_get(b, 1);
    nsub = bits_get(b, 6);
    nprog = bits_get(b, 4);
    nlay = bits_get(b, 3);
    if (!same_time || nsub || nprog || nlay) {
        latm_drop("streams", nsub << 16 | nprog << 8 | nlay);
        return -1;
    }
    if (c->version) {
        unsigned len = latm_value(b);
        unsigned start = b->pos;
        if (asc_parse(b, &c->asc) < 0 || b->pos - start > len) {
            latm_drop("asc", c->asc.aot);
            return -1;
        }
        b->pos = start + len;
    } else if (asc_parse(b, &c->asc) < 0) {
        latm_drop("asc", c->asc.aot);
        return -1;
    }
    c->flt = bits_get(b, 3);
    if (c->flt == 0)
        bits_get(b, 8);
    else if (c->flt == 1)
        c->frame_len = bits_get(b, 9);
    else {
        latm_drop("frametype", c->flt);
        return -1;
    }
    c->other = bits_get(b, 1);
    c->other_bits = 0;
    if (c->other) {
        if (c->version)
            c->other_bits = latm_value(b);
        else {
            int esc;
            do {
                esc = bits_get(b, 1);
                c->other_bits = c->other_bits << 8 | bits_get(b, 8);
            } while (esc && !b->over);
        }
    }
    if (bits_get(b, 1))
        bits_get(b, 8);
    return b->over ? -1 : 0;
}

static void cfg_set(const struct latm_cfg *c)
{
    if (latm.state != LATM_INBAND || c->asc.aot != latm.cfg.asc.aot || c->asc.rate != latm.cfg.asc.rate ||
        c->asc.chans != latm.cfg.asc.chans) {
        latm_log("config aot/rate", c->asc.aot, c->asc.rate);
        latm_log("config chans/version", c->asc.chans, c->version);
        if (c->asc.rate != latm.rate)
            latm_log("rate differs from stream", c->asc.rate, latm.rate);
        if (c->asc.aot != 2)
            latm_log("not AAC-LC", c->asc.aot, 0);
    }
    latm.cfg = *c;
    latm.state = LATM_INBAND;
}

static unsigned payload_len(struct latm_bits *b, const struct latm_cfg *c)
{
    unsigned len = 0, t;
    if (c->flt == 1)
        return c->frame_len + 20;
    do {
        t = bits_get(b, 8);
        len += t;
    } while (t == 255 && !b->over);
    return len;
}

static unsigned payload_copy(unsigned char *out, struct latm_bits *b, unsigned len)
{
    unsigned i;
    if ((b->pos & 7) == 0) {
        const unsigned char *s = b->p + (b->pos >> 3);
        for (i = 0; i < len; i++)
            out[i] = s[i];
    } else {
        const unsigned char *s = b->p + (b->pos >> 3);
        int sh = b->pos & 7;
        for (i = 0; i < len; i++)
            out[i] = s[i] << sh | s[i + 1] >> (8 - sh);
    }
    b->pos += len * 8;
    return len;
}

static int oob_fits(const unsigned char *p, unsigned n)
{
    unsigned len = 0, i = 0;
    while (i < n) {
        len += p[i];
        if (p[i++] != 255)
            return len && i + len == n;
    }
    return 0;
}

static unsigned latm_inband(unsigned char *p, unsigned n, int probe)
{
    struct latm_bits b = { p, 0, n * 8, 0 };
    struct latm_cfg c;
    unsigned len;
    if (!bits_get(&b, 1)) {
        if (smc_parse(&b, &c) < 0)
            return 0;
    } else if (probe || latm.state != LATM_INBAND) {
        if (!probe)
            latm_drop("noconfig", n);
        return 0;
    } else
        c = latm.cfg;
    len = payload_len(&b, &c);
    if (b.over || !len) {
        latm_drop("length", len);
        return 0;
    }
    if (probe && (b.pos + len * 8 + (c.other ? c.other_bits : 0) > b.end ||
                  b.end - (b.pos + len * 8 + (c.other ? c.other_bits : 0)) >= 8))
        return 0;
    if (b.pos + len * 8 > b.end) {
        latm_drop("short", len);
        return 0;
    }
    cfg_set(&c);
    return payload_copy(p, &b, len);
}

static unsigned latm_oob(unsigned char *p, unsigned n)
{
    struct latm_bits b = { p, 0, n * 8, 0 };
    unsigned len = payload_len(&b, &latm.cfg);
    if (b.over || !len || b.pos + len * 8 > b.end) {
        latm_drop("length", len);
        return 0;
    }
    return payload_copy(p, &b, len);
}

static int latm_complete(const unsigned char *p, unsigned n)
{
    struct latm_bits b = { p, 0, n * 8, 0 };
    struct latm_cfg c;
    unsigned len, end;
    if (latm.state == LATM_OOB)
        return oob_fits(p, n);
    if (!bits_get(&b, 1)) {
        if (smc_parse(&b, &c) < 0)
            return 1;
    } else if (latm.state != LATM_INBAND)
        return oob_fits(p, n);
    else
        c = latm.cfg;
    len = payload_len(&b, &c);
    if (b.over)
        return 0;
    end = b.pos + len * 8 + (c.other ? c.other_bits : 0);
    return end <= b.end && b.end - end < 8;
}

void nv_bt_latm_reset(int rate)
{
    latm.state = LATM_NONE;
    latm.rate = rate;
    latm.drops = 0;
    rd.pos = rd.end = rd.have = rd.body = rd.skip = 0;
    rd.unit = 0;
    latm_log("reset", rate, 0);
}

unsigned nv_bt_latm_depack(unsigned char *p, unsigned n)
{
    unsigned au;
    if (latm.state == LATM_OOB) {
        if (oob_fits(p, n))
            return latm_oob(p, n);
        latm_log("out-of-band framing lost", n, 0);
        latm.state = LATM_NONE;
    }
    if (latm.state == LATM_INBAND)
        return latm_inband(p, n, 0);
    au = latm_inband(p, n, 1);
    if (au)
        return au;
    if (oob_fits(p, n)) {
        latm.cfg.version = 0;
        latm.cfg.flt = 0;
        latm.cfg.other = 0;
        latm.cfg.other_bits = 0;
        latm.cfg.asc.aot = 2;
        latm.cfg.asc.rate = latm.rate;
        latm.cfg.asc.chans = 2;
        latm.state = LATM_OOB;
        latm_log("out-of-band config, AAC-LC stereo", latm.rate, n);
        return latm_oob(p, n);
    }
    latm_drop("noconfig", n);
    return 0;
}

static int latm_fill(void *fp)
{
    int n;

    if (rd.pos != rd.end)
        rd.in[0] = rd.in[rd.pos];
    rd.end -= rd.pos;
    rd.pos = 0;
    n = nv_bt_read_some(fp, rd.in + rd.end, IN_CAP - rd.end);
    if (n > 0)
        rd.end += n;
    return n;
}

int nv_bt_latm_read(void *fp, unsigned char *buf, unsigned cap, unsigned *len)
{
    unsigned n, k, au;
    int r;

    if (!fp)
        return 0x8000000a;
    *len = 0;
    if (cap > AU_CAP)
        cap = AU_CAP;
    for (;;) {
        n = rd.end - rd.pos;
        if (rd.skip) {
            k = n < rd.skip ? n : rd.skip;
            rd.pos += k;
            rd.skip -= k;
            if (!rd.skip)
                continue;
        } else if (rd.unit) {
            k = n < rd.body ? n : rd.body;
            memcpy(rd.au + rd.have, rd.in + rd.pos, k);
            rd.pos += k;
            rd.have += k;
            rd.body -= k;
            if (!rd.body) {
                rd.unit = 0;
                if (!rd.have || (!rd.mark && !latm_complete(rd.au, rd.have)))
                    continue;
                au = nv_bt_latm_depack(rd.au, rd.have);
                rd.have = 0;
                if (au) {
                    memcpy(buf, rd.au, au);
                    *len = au;
                    return 0;
                }
                continue;
            }
        } else if (n >= 2) {
            k = (rd.in[rd.pos] & 0x7f) << 8 | rd.in[rd.pos + 1];
            rd.mark = rd.in[rd.pos] & 0x80;
            rd.pos += 2;
            if (rd.have + k > cap) {
                latm_drop("toolong", rd.have + k);
                rd.have = 0;
                rd.skip = k;
            } else {
                rd.body = k;
                rd.unit = 1;
            }
            continue;
        }
        r = latm_fill(fp);
        if (r <= 0)
            return r < 0;
    }
}
