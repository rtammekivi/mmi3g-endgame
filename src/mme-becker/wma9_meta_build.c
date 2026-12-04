#include <stdlib.h>
#include <string.h>

#define FCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 | (s)[3])
#define WMB_MAX 101

struct wmb_vt {
    int pad[2];
    long long (*read)(void *, void *, long long);
};

struct wmb_src {
    int pad;
    struct wmb_vt *vt;
    void *ctrl;
    void *cookie;
};

struct wmb_cache {
    struct wmb_src *src;
    unsigned char *buf;
    unsigned size;
    unsigned base;
    unsigned nread;
    int seeked;
};

struct wmb_hdr {
    struct wmb_cache *cache;
    int f4[6];
    unsigned duration;
    unsigned preroll;
    int f24[3];
    int rate;
    int bitrate;
    int f38;
    unsigned short channels;
    short f3e;
    int f40[17];
    int drm;
    char drm_type[4];
    int f8c[21];
    unsigned (*get_data)(void *, unsigned, unsigned, unsigned char **);
    char pad[0x18c - 0xe4];
};

struct wmb_desc {
    unsigned short title_len;
    unsigned short author_len;
    unsigned short copyright_len;
    unsigned short description_len;
    unsigned short rating_len;
    char *title;
    char *author;
    char *copyright;
    char *description;
    char *rating;
};

struct wmb_ext {
    unsigned short name_len;
    char *name;
    unsigned short type;
    unsigned short len;
    void *value;
};

struct wmb_extdesc {
    unsigned short count;
    struct wmb_ext *descs;
};

struct wmb_meta {
    int len[WMB_MAX];
    int type[WMB_MAX];
    char *name[WMB_MAX];
    void *value[WMB_MAX];
    int keep[WMB_MAX];
    int count;
};

struct wmb_alias {
    const char *name;
    const char *alias;
};

extern struct wmb_alias wma9_aliases[9] __asm__("d_08225100");
extern const char s_duration[] __asm__("s_081dc930");

int wma9_parser_probe(struct wmb_src *src);
unsigned wma9_file_get_data(void *f, unsigned offset, unsigned len, unsigned char **data);
void *wma9_memdup(const void *src, int n);
int WMA_ParseAsfHeader(struct wmb_hdr *hdr, int full);
int WMAFileContentDesc(struct wmb_hdr *hdr, struct wmb_desc **desc);
int WMAFileExtendedContentDesc(struct wmb_hdr *hdr, struct wmb_extdesc **desc);
void WMAFileFreeHdr(struct wmb_hdr *hdr);

struct wmb_meta *wma9_meta_build(struct wmb_src *src) __asm__("FUN_08081ee0");

struct wmb_meta *wma9_meta_build(struct wmb_src *src)
{
    struct wmb_desc *cd = NULL;
    struct wmb_extdesc *ecd = NULL;
    struct wmb_hdr hdr;
    struct wmb_cache c = { 0, 0, 0, 0, 0, 0 };
    char name[0x400];
    struct wmb_hdr *hf;
    struct wmb_hdr *hfree;
    struct wmb_meta *meta = NULL;
    int j;

    if (wma9_parser_probe(src) == 0 || (meta = calloc(1, 0x7f8)) == NULL)
        return NULL;
    c.src = src;
    if ((c.buf = calloc(1, 0x2000)) == NULL)
        return meta;
    c.size = 0x2000;
    if ((int)(c.nread = src->vt->read(src->cookie, c.buf, c.size)) <= 0) {
        free(c.buf);
        return meta;
    }
    memset(&hdr, 0, sizeof(hdr));
    hdr.cache = &c;
    hdr.get_data = wma9_file_get_data;
    hf = &hdr;
    hfree = &hdr;
    if (WMA_ParseAsfHeader(&hdr, 1) != 0)
        goto fail;

    if ((meta->name[meta->count] = strdup("TrackCount")) == NULL)
        goto fail;
    if ((meta->value[meta->count] = malloc(4)) == NULL)
        goto fail;
    *(int *)meta->value[meta->count] = 1;
    meta->len[meta->count] = 4;
    meta->type[meta->count] = FCC("NUM4");
    meta->count++;

    if ((meta->name[meta->count] = strdup("MediaType")) == NULL)
        goto fail;
    if ((meta->value[meta->count] = malloc(4)) == NULL)
        goto fail;
    *(int *)meta->value[meta->count] = 0x80000004;
    meta->len[meta->count] = 4;
    meta->type[meta->count] = FCC("NUM4");
    meta->count++;

    if ((meta->name[meta->count] = strdup("Fourcc")) == NULL)
        goto fail;
    if ((meta->value[meta->count] = malloc(4)) == NULL)
        goto fail;
    *(int *)meta->value[meta->count] = FCC("WMAA");
    meta->len[meta->count] = 4;
    meta->type[meta->count] = FCC("NUM4");
    meta->count++;

    if ((meta->name[meta->count] = strdup(s_duration)) == NULL)
        goto fail;
    if ((meta->value[meta->count] = malloc(8)) == NULL)
        goto fail;
    *(unsigned long long *)meta->value[meta->count] = (unsigned long long)(hdr.duration - hdr.preroll) * 1000;
    meta->len[meta->count] = 8;
    meta->type[meta->count] = FCC("NUM8");
    meta->count++;

    if ((meta->name[meta->count] = strdup("Bitrate")) == NULL)
        goto fail;
    if ((meta->value[meta->count] = malloc(4)) == NULL)
        goto fail;
    *(int *)meta->value[meta->count] = hdr.bitrate * 8;
    meta->len[meta->count] = 4;
    meta->type[meta->count] = FCC("NUM4");
    meta->count++;

    if ((meta->name[meta->count] = strdup("Samplerate")) == NULL)
        goto fail;
    if ((meta->value[meta->count] = malloc(4)) == NULL)
        goto fail;
    *(int *)meta->value[meta->count] = hdr.rate;
    meta->len[meta->count] = 4;
    meta->type[meta->count] = FCC("NUM4");
    meta->count++;

    if ((meta->name[meta->count] = strdup("Channels")) == NULL)
        goto fail;
    if ((meta->value[meta->count] = malloc(4)) == NULL)
        goto fail;
    *(int *)meta->value[meta->count] = hdr.channels;
    meta->len[meta->count] = 4;
    meta->type[meta->count] = FCC("NUM4");
    meta->count++;

    if (hdr.drm) {
        char *p = hdr.drm_type;
        if (p[0] == 'D' && p[1] == 'R' && p[2] == 'M' && p[3] == 0) {
        if ((meta->name[meta->count] = strdup("Protected")) == NULL)
            goto fail;
        if ((meta->value[meta->count] = malloc(4)) == NULL)
            goto fail;
        *(int *)meta->value[meta->count] = 1;
        meta->len[meta->count] = 4;
        meta->type[meta->count] = FCC("NUM4");
        meta->count++;
    }
    }

    if (WMAFileContentDesc(hf, &cd) == 0 && cd != NULL) {
        if (cd->title_len && cd->title) {
            meta->len[meta->count] = cd->title_len;
            if ((meta->name[meta->count] = strdup("Name")) == NULL)
                goto fail;
            if ((meta->value[meta->count] = wma9_memdup(cd->title, cd->title_len)) == NULL)
                goto fail;
            meta->type[meta->count] = 'TXT2';
            meta->count++;
        }
        if (cd->author_len && cd->author) {
            meta->len[meta->count] = cd->author_len;
            if ((meta->name[meta->count] = strdup("Artist")) == NULL)
                goto fail;
            if ((meta->value[meta->count] = wma9_memdup(cd->author, cd->author_len)) == NULL)
                goto fail;
            meta->type[meta->count] = 'TXT2';
            meta->count++;
        }
        if (cd->copyright_len && cd->copyright) {
            meta->len[meta->count] = cd->copyright_len;
            if ((meta->name[meta->count] = strdup("Copyright")) == NULL)
                goto fail;
            if ((meta->value[meta->count] = wma9_memdup(cd->copyright, cd->copyright_len)) == NULL)
                goto fail;
            meta->type[meta->count] = 'TXT2';
            meta->count++;
        }
        if (cd->description_len && cd->description) {
            meta->len[meta->count] = cd->description_len;
            if ((meta->name[meta->count] = strdup("Description")) == NULL)
                goto fail;
            if ((meta->value[meta->count] = wma9_memdup(cd->description, cd->description_len)) == NULL)
                goto fail;
            meta->type[meta->count] = 'TXT2';
            meta->count++;
        }
        if (cd->rating_len && cd->rating) {
            meta->len[meta->count] = cd->rating_len;
            if ((meta->name[meta->count] = strdup("Rating")) == NULL)
                goto fail;
            if ((meta->value[meta->count] = wma9_memdup(cd->rating, cd->rating_len)) == NULL)
                goto fail;
            meta->type[meta->count] = 'TXT2';
            meta->count++;
        }
    }

    if (WMAFileExtendedContentDesc(hf, &ecd) == 0 && ecd != NULL) {
        int i;
        for (i = 0; meta->count <= 99 && i < ecd->count; i++) {
            for (j = 0; j < ecd->descs[i].name_len / 2; j++)
                name[j] = ecd->descs[i].name[j * 2];
            if ((meta->name[meta->count] = strdup(name)) == NULL)
                goto fail;
            switch (ecd->descs[i].type) {
            case 0:
                meta->type[meta->count] = 'TXT2';
                break;
            case 2:
                meta->type[meta->count] = FCC("BOOL");
                break;
            case 1:
                meta->type[meta->count] = 'BINA';
                break;
            case 5:
                meta->type[meta->count] = 'NUM2';
                break;
            case 3:
                meta->type[meta->count] = 'NUM4';
                break;
            case 4:
                meta->type[meta->count] = 'NUM8';
                break;
            }
            meta->len[meta->count] = ecd->descs[i].len;
            if ((meta->value[meta->count] = wma9_memdup(ecd->descs[i].value, meta->len[meta->count])) == NULL)
                goto fail;
            meta->count++;
            for (j = 0; j < sizeof(wma9_aliases) / sizeof(wma9_aliases[0]); j++) {
                if (strcmp(wma9_aliases[j].name, meta->name[meta->count - 1]) == 0) {
                    meta->keep[meta->count] = 1;
                    if ((meta->name[meta->count] = strdup(wma9_aliases[j].alias)) == NULL)
                        goto fail;
                    meta->type[meta->count] = meta->type[meta->count - 1];
                    meta->value[meta->count] = meta->value[meta->count - 1];
                    meta->len[meta->count] = meta->len[meta->count - 1];
                    meta->count++;
                    break;
                }
            }
        }
    }
fail:
    free(c.buf);
    WMAFileFreeHdr(hfree);
    return meta;
}
