#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include "mp4_vstream.h"

void AoLog(int level, const char *fmt, ...);

struct avc_nal {
    unsigned char *data;
    unsigned char *buf;
    short len;
    short buflen;
    short offset;
    short pad;
};

struct avcc {
    char profile;
    char compat;
    char level;
    char nal_len;
    char nsps;
    char npps;
    char pad[2];
    struct avc_nal *sps;
    struct avc_nal *pps;
};

int mp4_is_supported(struct vstream *vs);

int mp4_probe(struct mp4_src *src)
{
    struct vstream vs;

    if (vstream_open(&vs, src, 500, 1, 2))
        return 0;
    if (!mp4_is_supported(&vs)) {
        vstream_close(&vs);
        return 0;
    }
    vstream_close(&vs);
    return 80;
}

#define AVCC_NALS(n, list) \
    for (i = 0; i < a->n; i++) { \
        a->list[i].len = p[pos] << 8 | p[pos + 1]; \
        pos += 2; \
        if ((a->list[i].data = calloc(1, a->list[i].len)) == 0) \
            return 12; \
        memcpy(a->list[i].data, p + pos, a->list[i].len); \
        pos += a->list[i].len; \
        if ((a->list[i].buf = calloc(1, a->list[i].len + a->nal_len)) == 0) \
            return 12; \
        a->list[i].buflen = a->list[i].len + a->nal_len; \
        memcpy(a->list[i].buf + a->nal_len, a->list[i].data, a->list[i].len); \
        switch (a->nal_len) { \
        case 1: \
            *a->list[i].buf = a->list[i].len; \
            break; \
        case 2: \
            *(unsigned short *)a->list[i].buf = htons(a->list[i].len); \
            break; \
        case 4: \
            *(unsigned int *)a->list[i].buf = htonl(a->list[i].len); \
            break; \
        default: \
            AoLog(6, "MP4Parser: invalid NAL size_length detected\n"); \
            break; \
        } \
        if (offset) { \
            a->list[i].offset = *offset; \
            *offset += a->list[i].buflen; \
        } \
    }

int parse_avcc_box(unsigned char *p, struct avcc *a, short *offset)
{
    int i;
    int pos = 1;

    a->profile = p[pos++];
    a->compat = p[pos++];
    a->level = p[pos++];
    a->nal_len = (p[pos++] & 3) + 1;
    a->nsps = p[pos++] & 0x1f;
    a->sps = calloc(1, a->nsps * sizeof(struct avc_nal));
    if (a->sps == 0)
        return 12;
    AVCC_NALS(nsps, sps)
    a->npps = p[pos++];
    a->pps = calloc(1, a->npps * sizeof(struct avc_nal));
    AVCC_NALS(npps, pps)
    return 0;
}
