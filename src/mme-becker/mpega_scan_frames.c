#include <stddef.h>

struct mpega_io {
    void *f0;
    void *f4;
    void *f8;
    long long (*read)(void *h, void *buf, int len, int flags);
    void *f10;
    long long (*seek)(void *h, long long off, int whence);
    long long (*tell)(void *h);
};

struct mpega_src {
    char *path;
    struct mpega_io *io;
    void *f8;
    void *handle;
};

extern int mpega_rates[4] __asm__("d_081f6b4c");
int mpega_frame_bytes(unsigned char *h) __asm__("FUN_0810a400");
int mpega_frame_bitrate(unsigned char *h, int *rate) __asm__("FUN_0810a320");
int mpega_find_header(unsigned char *buf, int len, int *offset, unsigned char *ref);

int mpega_scan_frames(struct mpega_src *s, unsigned int segs, int frames, unsigned int start, long long size,
                      int *framelen, int *bitrate, int *rate)
{
    unsigned char buf[0x1344];
    int srate;
    int off;
    unsigned int first;
    long long saved;
    long long o;
    unsigned int pos;
    unsigned int sum_br;
    unsigned int sum_size;
    unsigned int i;
    unsigned int nframes;
    int *ratep;
    int cnt, n, fsz, len, br, mpeg25, layer, lsf, idx, sr;
    unsigned char *p, *ref, *h;

    first = 0;
    pos = 0;
    sum_br = 0;
    sum_size = 0;
    srate = 0;
    nframes = 1;
    ratep = &srate;
    if (s == NULL || segs == 0 || frames == 0)
        return 22;
    if (size <= 0)
        return 4002;
    saved = s->io->tell(s->handle);
    if (saved < 0)
        return 4002;
    size -= start;
    if (size <= 23)
        return 22;
    for (i = 0; i < segs; i++) {
        cnt = frames;
        o = start + size / segs * (int)i;
        if (s->io->seek(s->handle, o, 0) < 0)
            goto fail;
        while (cnt > 0) {
            ref = NULL;
            p = buf;
            n = s->io->read(s->handle, buf, sizeof(buf), 0);
            if (n < 24) {
                i = segs;
                break;
            }
            while (cnt > 0 && n > 3 && mpega_find_header(p, n, &off, ref) == 0) {
                if (sum_size)
                    nframes++;
                fsz = mpega_frame_bytes(p + off);
                sum_size += fsz;
                sum_br += mpega_frame_bitrate(p + off, ratep);
                if (ref)
                    ratep = NULL;
                ref = p + off;
                if (sum_br == 0) {
                    if (first != 0) {
                        h = ref;
                        mpeg25 = h[0] == 0xff && (h[1] & 0xf0) == 0xe0;
                        layer = 3 - ((h[1] & 6) >> 1);
                        lsf = (((signed char)h[1] >> 3) ^ 1) & 1;
                        idx = (h[2] & 0xf0) >> 4;
                        len = pos + off - first + 4;
                        if (lsf) {
                            if (mpeg25)
                                sr = mpega_rates[idx] >> 2;
                            else
                                sr = mpega_rates[idx] >> 1;
                        } else {
                            sr = mpega_rates[idx];
                        }
                        if (layer)
                            br = len * sr / 144;
                        else
                            br = len * sr / 12;
                        if (s->io->seek(s->handle, 0, 0) < 0)
                            goto fail;
                        if ((unsigned int)(br - 1) > 447999 || len <= 0 || srate <= 0)
                            return 48;
                        if (bitrate)
                            *bitrate = br;
                        if (framelen)
                            *framelen = len;
                        if (rate)
                            *rate = srate;
                        return 0;
                    } else {
                        first = pos + off;
                        fsz += 4;
                    }
                }
                cnt--;
                p += off + fsz;
                n -= off + fsz;
            }
            pos += p - buf;
        }
    }
    if (s->io->seek(s->handle, saved, 0) < 0) {
fail:
        return 4002;
    }
    if (sum_br == 0 || sum_size == 0)
        return 48;
    if (framelen)
        *framelen = sum_size / nframes;
    if (bitrate)
        *bitrate = sum_br / nframes;
    if (rate)
        *rate = srate;
    return 0;
}
