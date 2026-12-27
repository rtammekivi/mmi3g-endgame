/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: s_082b2f70=0x082b2f70 */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream {
    u32 available;
    char pad[32];
    int (*read_data)(Mp4Stream *s, u32 n, char *out, const char *m);
    char *base;
    u8 *ptr;
};

struct Mp4Desc {
    u32 tag;
    u32 size;
    const char *name;
    u32 bytes_read;
};

struct Mp4Iod : Mp4Desc {
    char pad[28];
    u32 od_id;
    u32 inline_flag;
    u32 url_len;
    char *url;
    u32 od_profile;
    u32 scene_profile;
    u32 audio_profile;
    u32 visual_profile;
    u32 graphics_profile;
    void *es_inc;
    void *es;
    void *oci;
    void *ipmp;
    void *ext;
};

extern const char s_082b2f70[] __asm__("s_082b2f70");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_parse_desc(Mp4Stream *s, Mp4Desc **d) __asm__("FUN_08135d20");

#define GET8(field)                                                                                                    \
    *(u8 *)&self->field = *is->ptr;                                                                                    \
    is->ptr++;                                                                                                         \
    is->available--;                                                                                                   \
    self->bytes_read++;

int mp4_iod_create_from(Mp4Desc *s, Mp4Stream *is) __asm__("FUN_08134180");
int mp4_iod_create_from(Mp4Desc *s, Mp4Stream *is)
{
    int err;
    Mp4Iod *self = (Mp4Iod *)s;
    u32 val;
    u8 *p;
    u32 url_flag;
    Mp4Desc *desc;
    err = 0;
    p = (u8 *)&val;
    p[0] = is->ptr[1];
    p[1] = is->ptr[0];
    is->ptr += 2;
    is->available -= 2;
    self->bytes_read += 2;
    self->od_id = val >> 6;
    url_flag = (val >> 5) & 1;
    self->inline_flag = (val >> 4) & 1;
    if (url_flag) {
        GET8(url_len);
        self->url = (char *)mp4_calloc(self->url_len);
        if (self->url == 0) {
            err = -3;
            goto bail;
        }
        err = is->read_data(is, self->url_len, self->url, s_082b2f70);
        if (err)
            goto bail;
        self->bytes_read += self->url_len;
        goto test;
    } else {
        GET8(od_profile);
        GET8(scene_profile);
        GET8(audio_profile);
        GET8(visual_profile);
        GET8(graphics_profile);
        if (self->bytes_read >= self->size)
            goto bail;
    }
    for (;;) {
        err = mp4_parse_desc(is, &desc);
        if (err)
            goto bail;
        if (desc->tag >= 0x40 && desc->tag <= 0x5f)
            err = mp4_list_add(desc, self->oci);
        else
            switch (desc->tag) {
            case 3:
                err = mp4_list_add(desc, self->es);
                break;
            case 14:
                err = mp4_list_add(desc, self->es_inc);
                break;
            case 10:
                err = mp4_list_add(desc, self->ipmp);
                break;
            default:
                err = mp4_list_add(desc, self->ext);
                break;
            }
        if (err)
            goto bail;
        self->bytes_read += desc->size;
    test:
        if (self->bytes_read >= self->size)
            goto bail;
    }
bail:
    return err;
}
