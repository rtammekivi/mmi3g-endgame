struct nv_file {
    unsigned mode;
    int handle;
};

int read(int fd, void *buf, unsigned n);
int *__get_errno_ptr(void);
void *memmove(void *d, const void *s, unsigned n);
int sprintf(char *s, const char *fmt, ...);
void iom_dbg_line(const char *line, int len);
int nv_bt_src_stopping(void *dev);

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

enum { LATM_NONE, LATM_INBAND, LATM_OOB };

enum { SBC_SYNCWORD = 0x9c, SBC_BLOCK = 1040, SBC_HEADER = 13 };
enum { SBC_MONO, SBC_DUAL_CHANNEL, SBC_STEREO, SBC_JOINT_STEREO };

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

struct aac_ics {
    int eight;
    int max_sfb;
    int groups;
};

static int aac_ics_info(struct latm_bits *b, struct aac_ics *s)
{
    int i;
    bits_get(b, 1);
    s->eight = bits_get(b, 2) == 2;
    bits_get(b, 1);
    s->groups = 1;
    if (s->eight) {
        s->max_sfb = bits_get(b, 4);
        for (i = 0; i < 7; i++)
            if (!bits_get(b, 1))
                s->groups++;
        return 0;
    }
    s->max_sfb = bits_get(b, 6);
    return bits_get(b, 1) ? -1 : 0;
}

static int aac_ics_silent(struct latm_bits *b, struct aac_ics *s, int common)
{
    int g, k, len, inc, esc;
    bits_get(b, 8);
    if (!common && aac_ics_info(b, s) < 0)
        return 0;
    esc = s->eight ? 7 : 31;
    for (g = 0; g < s->groups; g++)
        for (k = 0; k < s->max_sfb; k += len) {
            if (bits_get(b, 4) != 0)
                return 0;
            len = 0;
            do {
                inc = bits_get(b, s->eight ? 3 : 5);
                len += inc;
            } while (inc == esc && !b->over);
            if (len == 0)
                return 0;
        }
    if (bits_get(b, 1) || bits_get(b, 1) || bits_get(b, 1))
        return 0;
    return !b->over && b->pos <= b->end;
}

int nv_bt_aac_silent(const unsigned char *p, unsigned n)
{
    struct latm_bits b = { p, 0, n * 8, 0 };
    struct aac_ics s;
    int chans = 0, cnt, i;

    while (!b.over && b.pos + 3 <= b.end) {
        switch (bits_get(&b, 3)) {
        case 0:
        case 3:
            bits_get(&b, 4);
            if (!aac_ics_silent(&b, &s, 0))
                return 0;
            chans++;
            break;
        case 1:
            bits_get(&b, 4);
            if (bits_get(&b, 1)) {
                if (aac_ics_info(&b, &s) < 0)
                    return 0;
                if (bits_get(&b, 2) == 1)
                    b.pos += s.groups * s.max_sfb;
                if (!aac_ics_silent(&b, &s, 1) || !aac_ics_silent(&b, &s, 1))
                    return 0;
            } else if (!aac_ics_silent(&b, &s, 0) || !aac_ics_silent(&b, &s, 0))
                return 0;
            chans++;
            break;
        case 4:
            bits_get(&b, 4);
            i = bits_get(&b, 1);
            cnt = bits_get(&b, 8);
            if (cnt == 255)
                cnt += bits_get(&b, 8);
            if (i)
                b.pos = (b.pos + 7) & ~7u;
            b.pos += cnt * 8;
            break;
        case 6:
            cnt = bits_get(&b, 4);
            if (cnt == 15)
                cnt += bits_get(&b, 8) - 1;
            b.pos += cnt * 8;
            break;
        case 7:
            return chans > 0;
        default:
            return 0;
        }
    }
    return 0;
}

void nv_bt_latm_reset(int rate)
{
    latm.state = LATM_NONE;
    latm.rate = rate;
    latm.drops = 0;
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

static int latm_read_exact(void *src, void *fp, unsigned char *dst, unsigned n)
{
    struct nv_file *f = fp;
    unsigned got = 0;
    while (got < n) {
        int k;
        if (nv_bt_src_stopping(src))
            return 0;
        k = read(f->handle, dst + got, n - got);
        if (k < 0) {
            if (*__get_errno_ptr() == 4 && !nv_bt_src_stopping(src))
                continue;
            return 0;
        }
        if (k == 0)
            return 0;
        got += (unsigned)k;
    }
    return 1;
}

static unsigned read_ready(void *src, void *fp, unsigned char *dst, unsigned n)
{
    struct nv_file *f = fp;
    int k;
    do {
        if (nv_bt_src_stopping(src))
            return 0;
        k = read(f->handle, dst, n);
    } while (k < 0 && *__get_errno_ptr() == 4);
    return k > 0 ? k : 0;
}

int nv_bt_pcm_read(void *src, void *fp, unsigned char *buf, unsigned cap, unsigned *len)
{
    unsigned got;

    if (!fp)
        return 0x8000000a;
    *len = 0;
    got = read_ready(src, fp, buf, cap);
    if (got & 3) {
        if (!latm_read_exact(src, fp, buf + got, 4 - (got & 3)))
            return 0;
        got = (got + 3) & ~3u;
    }
    *len = got;
    return 0;
}

static unsigned sbc_crc(const unsigned char *p, unsigned bits)
{
    unsigned crc = 0x0f, i, byte;

    for (i = 0; i < 16 + bits; i++) {
        byte = i < 16 ? p[1 + (i >> 3)] : p[4 + ((i - 16) >> 3)];
        crc = crc << 1 ^ (((crc >> 7 ^ byte >> (7 - (i & 7))) & 1) ? 0x1d : 0);
    }
    return crc & 0xff;
}

static unsigned sbc_frame_size(const unsigned char *p, unsigned n)
{
    unsigned subbands, blocks, mode, bits, factors;

    if (p[0] != SBC_SYNCWORD)
        return 0;
    if (n < 4)
        return SBC_HEADER;
    subbands = p[1] & 1 ? 8 : 4;
    blocks = ((p[1] >> 4 & 3) + 1) * 4;
    mode = p[1] >> 2 & 3;
    bits = blocks * p[2];
    factors = subbands * (mode == SBC_MONO ? 4 : 8) + (mode == SBC_JOINT_STEREO ? subbands : 0);
    if (p[2] < 2 || p[2] > subbands * (mode == SBC_MONO || mode == SBC_DUAL_CHANNEL ? 16 : 32))
        return 0;
    if (n < SBC_HEADER)
        return SBC_HEADER;
    if (sbc_crc(p, factors) != p[3])
        return 0;
    if (mode == SBC_DUAL_CHANNEL)
        bits *= 2;
    if (mode == SBC_JOINT_STEREO)
        bits += subbands;
    return 4 + (mode == SBC_MONO ? subbands / 2 : subbands) + (bits + 7) / 8;
}

int nv_bt_sbc_read(void *src, void *fp, unsigned char *buf, unsigned *len)
{
    unsigned have = 0, start, end, size, got;

    if (!fp)
        return 0x8000000a;
    *len = 0;
    for (;;) {
        got = read_ready(src, fp, buf + have, SBC_BLOCK - have);
        if (!got)
            return 0;
        have += got;
        for (start = 0; start < have && (size = sbc_frame_size(buf + start, have - start)) == 0; start++)
            ;
        if (start) {
            have -= start;
            memmove(buf, buf + start, have);
        }
        for (end = 0; end < have && (size = sbc_frame_size(buf + end, have - end)) != 0 && end + size <= have; end += size)
            ;
        if (end == 0)
            continue;
        while (end < have && size != 0) {
            if (!latm_read_exact(src, fp, buf + have, end + size - have))
                return 0;
            have = end + size;
            size = sbc_frame_size(buf + end, have - end);
            if (size != 0 && end + size <= have) {
                end += size;
                break;
            }
        }
        *len = end;
        return 0;
    }
}

int nv_bt_latm_read(void *src, void *fp, unsigned char *buf, unsigned cap, unsigned *len)
{
    unsigned char hdr[2];
    unsigned n, au, mark, have = 0;
    if (!fp)
        return 0x8000000a;
    *len = 0;
    for (;;) {
        if (!latm_read_exact(src, fp, hdr, 2))
            return 0;
        n = (hdr[0] & 0x7f) << 8 | hdr[1];
        mark = hdr[0] & 0x80;
        if (have + n > cap) {
            latm_drop("toolong", have + n);
            have = 0;
            while (n) {
                unsigned k = n < cap ? n : cap;
                if (!latm_read_exact(src, fp, buf, k))
                    return 0;
                n -= k;
            }
            continue;
        }
        if (n && !latm_read_exact(src, fp, buf + have, n))
            return 0;
        have += n;
        if (!have || (!mark && !latm_complete(buf, have)))
            continue;
        au = nv_bt_latm_depack(buf, have);
        have = 0;
        if (au) {
            *len = au;
            return 0;
        }
    }
}
