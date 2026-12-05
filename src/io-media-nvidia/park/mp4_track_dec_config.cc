/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
typedef unsigned u32;

struct Mp4Rd {
    int (*destroy)(Mp4Rd *r);
    void *get_cur;
    void *set_cur;
    void *seek;
    int (*read)(Mp4Rd *r, void *buf, u32 *len, u32 *flags, u32 *cts, u32 *dts, u32 *dur);
    int (*read_prev)(Mp4Rd *r, void *buf, u32 *len, u32 *flags, u32 *cts, u32 *dts, u32 *dur);
    int (*read_frame)(Mp4Rd *r, unsigned char **out, u32 *len);
};

struct Mp4List {
    char pad[8];
    u32 count;
};

struct Mp4Dsi {
    char pad[36];
    u32 size;
    unsigned char *data;
};

struct Mp4DecCfg {
    char pad[52];
    u32 buf_size;
    u32 x56;
    Mp4Dsi *dsi;
};

struct Mp4Esd {
    char pad[64];
    Mp4DecCfg *cfg;
};

struct Mp4Esds {
    char pad[64];
    void *x64;
    void *x68;
    void *x72;
    void *x76;
    Mp4Esd *esd;
};

struct Mp4AvcC {
    char pad[69];
    unsigned char profile;
    char pad2[3];
    unsigned char level;
    unsigned char x74;
    unsigned char nsps;
    unsigned short *sps_len;
    unsigned char **sps;
    unsigned char npps;
    unsigned short *pps_len;
    unsigned char **pps;
};

struct Mp4Entry {
    u32 type;
    char pad0[16];
    u32 x20;
    char pad[48];
    Mp4Esds *esds;
    char pad2[20];
    u32 x96;
    u32 x100;
    u32 x104;
    char pad3[52];
    Mp4AvcC *avcc;
};

struct Mp4Stsd {
    char pad[88];
    Mp4List *entries;
};

struct Mp4Stbl {
    char pad[100];
    Mp4Stsd *stsd;
};

struct Mp4Minf {
    char pad[104];
    Mp4Stbl *stbl;
};

struct Mp4Media {
    char pad[100];
    Mp4Minf *minf;
};

struct Mp4Trk {
    char pad[40];
    Mp4Media *media;
};

int mp4_rd_ed60(Mp4Rd *r) __asm__("FUN_0812ed60");
int mp4_list_entry(Mp4List *l, u32 i, Mp4Entry **e) __asm__("FUN_081338a0");
int mp4_set_handle_size(unsigned char **h, u32 size) __asm__("FUN_08134760");
extern "C" void *memcpy(void *d, const void *s, unsigned n);

int mp4_track_dec_config(Mp4Trk *t, unsigned char **out, u32 *len) __asm__("FUN_0812de80");
int mp4_track_dec_config(Mp4Trk *t, unsigned char **out, u32 *len)
{
    int err;
    Mp4Media *media;
    Mp4Minf *minf;
    Mp4Stbl *stbl;
    Mp4Stsd *stsd;
    Mp4Entry *e;
    Mp4Dsi *dsi;
    Mp4AvcC *avcc;
    u32 sps_size[8];
    u32 pps_size[8];
    u32 total;
    unsigned char *p;
    u32 i, j;

    total = 0;
    err = 0;
    if (!t || !(media = t->media)) {
        err = -2;
        goto bail;
    }
    if (!(minf = media->minf) || !(stbl = minf->stbl) || !(stsd = stbl->stsd)) {
        err = -8;
        goto bail;
    }
    for (i = 0; i < stsd->entries->count; i++) {
        err = mp4_list_entry(stsd->entries, i, &e);
        if (__builtin_expect(err, 0)) {
            *len = 0;
            goto bail;
        }
        if (e->type == 0x6d703476) {
            dsi = e->esds->esd->cfg->dsi;
            err = mp4_set_handle_size(out, dsi->size);
            if (err)
                goto bail;
            memcpy(*out, dsi->data, dsi->size);
            *len = dsi->size;
            break;
        }
        if (e->type == 0x73323633) {
            *len = err;
            break;
        }
        if (e->type == 0x61766331) {
            Mp4Entry *a = e;
            a->x20 = err;
            avcc = a->avcc;
            for (j = 0; j < avcc->nsps; j++) {
                a->x20 = avcc->sps_len[j];
                sps_size[j] = a->x20;
                total += a->x20 + 2;
            }
            for (j = 0; j < avcc->npps; j++) {
                a->x20 = avcc->pps_len[j];
                pps_size[j] = a->x20;
                total += a->x20 + 2;
            }
            err = mp4_set_handle_size(out, total);
            if (err)
                goto bail;
            p = *out;
            for (j = 0; j < avcc->nsps; j++) {
                {
                    unsigned short v = avcc->sps_len[j];
                    p[0] = v >> 8;
                    p[1] = v;
                }
                memcpy(p + 2, avcc->sps[j], sps_size[j]);
                p += sps_size[j] + 2;
            }
            for (j = 0; j < avcc->npps; j++) {
                {
                    unsigned short v = avcc->pps_len[j];
                    p[0] = v >> 8;
                    p[1] = v;
                }
                memcpy(p + 2, avcc->pps[j], pps_size[j]);
                p += pps_size[j] + 2;
            }
            *len = total;
            break;
        }
    }
    if (i == stsd->entries->count)
        err = -1;
bail:
    return err;
}
