/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct edid2_map {
    unsigned char detailed : 2;
    unsigned char ranges : 3;
    unsigned char lum : 1;
    unsigned char pref : 2;
    unsigned char timings : 3;
    unsigned char codes : 5;
};

struct edid_timing {
    unsigned short width;
    unsigned short height;
    float hfreq;
    float vfreq;
    unsigned int active;
    unsigned int hsync;
    unsigned int vsync;
    unsigned int total;
    unsigned int clock;
    unsigned int flags;
};

struct nvma_rec {
    float aspect;
    float gamma_r;
    float gamma_g;
    float gamma_b;
    unsigned char type;
    unsigned char on;
    char pad12[2];
    int x14[10];
    struct edid_timing timing;
    char pad60[4];
    float vmin;
    float vmax;
    float hmin;
    float hmax;
    float red_x;
    float red_y;
    float green_x;
    float green_y;
    float blue_x;
    float blue_y;
    float white_x;
    float white_y;
    unsigned int valid;
    unsigned char edid[256];
};

static inline void edid_detailed(struct edid_timing *t, const unsigned char *p)
{
    t->width = p[2] | ((p[4] >> 4) << 8);
    t->height = p[5] | ((p[7] >> 4) << 8);
    t->active = t->width | (t->height << 16);
    t->hsync = ((p[8] | ((p[11] & 0xc0) << 2)) + t->width) | ((p[9] | ((p[11] & 0x30) << 4)) << 16);
    t->vsync = (((p[10] >> 4) | ((p[11] & 0x0c) << 2)) + t->height) | (((p[10] & 0x0f) | ((p[11] & 0x03) << 4)) << 16);
    t->total = ((p[3] | ((p[4] & 0x0f) << 8)) + t->width) | (((p[6] | ((p[7] & 0x0f) << 8)) + t->height) << 16);
    t->clock = p[0] | (p[1] << 8);
    t->flags = 0;
    if (!(p[17] & 4))
        t->flags |= 2;
    if (!(p[17] & 2))
        t->flags |= 1;
    t->hfreq = (float)t->clock * 10.0 / (float)(t->total & 0xffff);
    t->vfreq = t->hfreq * 1000.0 / (float)(t->total >> 16);
}

void nvma_edid_parse(struct nvma_rec *r) __asm__("FUN_08150b80");
void nvma_edid_parse(struct nvma_rec *r)
{
    unsigned char *d;
    struct edid_timing *t = &r->timing;
    unsigned char version = r->edid[0];
    int i;
    unsigned char *dtd;
    if (!version)
        version = (r->edid[18] << 4) | r->edid[19];
    d = r->edid;
    if (version >= 0x20) {
        int n = 0;
        r->gamma_r = (float)(d[86] + 100) / 100.0;
        r->gamma_g = r->gamma_r;
        r->gamma_b = r->gamma_r;
        if (d[87] != 0xff)
            r->gamma_r = (float)(d[87] + 100) / 100.0;
        if (d[88] != 0xff)
            r->gamma_g = (float)(d[88] + 100) / 100.0;
        if (d[89] != 0xff)
            r->gamma_b = (float)(d[89] + 100) / 100.0;
        if (*(unsigned short *)&d[114] && *(unsigned short *)&d[116])
            r->aspect = (float)*(unsigned short *)&d[114] / (float)*(unsigned short *)&d[116];
        if (((struct edid2_map *)&d[126])->lum) {
            n = d[128] & 0x1f;
            if (d[128] & 0x80)
                n *= 3;
            n++;
        }
        if (((struct edid2_map *)&d[126])->ranges) {
            unsigned char *p = &d[128 + n];
            r->vmin = (float)((p[0] << 2) + (p[4] >> 6));
            r->vmax = (float)((p[1] << 2) + ((p[4] & 0x30) >> 4));
            r->hmin = (float)((p[2] << 2) + ((p[4] & 0x0c) >> 2));
            r->hmax = (float)((p[3] << 2) + (p[4] & 0x03));
            r->valid |= 2;
            n += ((struct edid2_map *)&d[126])->ranges * 8;
        }
        n += ((struct edid2_map *)&d[126])->detailed * 27;
        n += (d[127] >> 3) * 4;
        if (d[127] & 7) {
            dtd = &d[128 + n];
            edid_detailed(t, dtd);
            r->valid |= 4;
        }
    } else {
        if (d[21] && d[22])
            r->aspect = (float)d[21] / (float)d[22];
        r->gamma_r = (float)(d[23] + 100) / 100.0;
        r->gamma_g = r->gamma_r;
        r->gamma_b = r->gamma_r;
        for (i = 0; i < 4; i++) {
            dtd = &d[54 + i * 18];
            if (dtd[0] || dtd[1]) {
                edid_detailed(t, dtd);
                r->valid |= 4;
                break;
            }
        }
        for (i = 0; i < 4; i++) {
            unsigned char *p = &d[54 + i * 18];
            if (!p[0] && !p[1] && p[3] == 0xfd) {
                r->vmin = (float)p[5];
                r->vmax = (float)p[6];
                r->hmin = (float)p[7];
                r->hmax = (float)p[8];
                r->valid |= 2;
                break;
            }
        }
        unsigned short red_x = (d[25] >> 6) | (d[27] << 2);
        r->red_x = (float)red_x / 1024.0;
        unsigned short red_y = (d[28] << 2) | ((d[25] >> 4) & 3);
        r->red_y = (float)red_y / 1024.0;
        unsigned short green_x = (d[29] << 2) | ((d[25] >> 2) & 3);
        r->green_x = (float)green_x / 1024.0;
        unsigned short green_y = (d[30] << 2) | (d[25] & 3);
        r->green_y = (float)green_y / 1024.0;
        unsigned short blue_x = (d[31] << 2) | (d[26] >> 6);
        r->blue_x = (float)blue_x / 1024.0;
        unsigned short blue_y = (d[32] << 2) | ((d[26] >> 4) & 3);
        r->blue_y = (float)blue_y / 1024.0;
        unsigned short white_x = (d[33] << 2) | ((d[26] >> 2) & 3);
        r->white_x = (float)white_x / 1024.0;
        unsigned short white_y = (d[34] << 2) | (d[26] & 3);
        r->white_y = (float)white_y / 1024.0;
    }
    if (r->aspect == 0.0 && (r->valid & 4))
        r->aspect = (float)t->width / (float)t->height;
    r->valid |= 1;
}
