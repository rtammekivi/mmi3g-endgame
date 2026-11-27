/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: AoOpenFilespec=0x08045d80 AoFindMetadataParser=0x08045624 __divdi3_i4=0x08045630 */
struct mm_info;
struct mm_tags;

struct audio_info {
    unsigned char fourcc[4];
    char pad[0x1c];
    int bitrate;
    int samplerate;
    long long duration;
    unsigned char channels;
    char pad2[2];
    unsigned char prot;
    char pad3[12];
};

typedef int (*mm_tag_get)(void *ctx, const char *key, int idx, void **data, unsigned *fcc, int *len);

struct ao_stream;

struct ao_stream_funcs {
    void *x0;
    void (*close)(struct ao_stream *s);
};

struct ao_stream {
    void *x0;
    const struct ao_stream_funcs *funcs;
};

struct ao_metaparser {
    void *x0;
    void (*close)(void *ctx);
    mm_tag_get get;
};

extern const char str_rb[] __asm__("s_082a1b78");
extern const char str_bitrate[] __asm__("s_082a1b7c");
extern const char str_duration[] __asm__("s_082a1b20");
extern const char str_samplerate[] __asm__("s_082a1b84");
extern const char str_channels[] __asm__("s_082a1b90");
extern const char str_protected[] __asm__("s_082a1b9c");
extern const char str_fourcc[] __asm__("s_082a1ba8");

struct ao_stream *AoOpenFilespec(const char *path, const char *mode);
const struct ao_metaparser *AoFindMetadataParser(struct ao_stream *s, void **ctx);
void mm_get_tags(mm_tag_get get, void *ctx, struct mm_info *info, struct mm_tags *t) __asm__("FUN_08082680");

int mm_file_meta(struct mm_info *info, struct mm_tags *tags, struct audio_info *ai, const char *path) __asm__("FUN_080828e0");

#define FCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 | (s)[3])
#define NUM2 FCC("NUM2")
#define NUM4 FCC("NUM4")
#define NUM8 FCC("NUM8")

int mm_file_meta(struct mm_info *info, struct mm_tags *tags, struct audio_info *ai, const char *path)
{
    void *ctx;
    void *data;
    unsigned fcc;
    int len;
    struct ao_stream *s;
    const struct ao_metaparser *mp;

    s = AoOpenFilespec(path, str_rb);
    if (s == 0)
        return -1;
    mp = AoFindMetadataParser(s, &ctx);
    if (mp == 0)
        goto fail;
    mm_get_tags(mp->get, ctx, info, tags);
    if (mp->get(ctx, str_bitrate, 0, &data, &fcc, &len))
        ai->bitrate = fcc == NUM2 ? *(short *)data : fcc == NUM4 ? *(int *)data : fcc == NUM8 ? *(int *)data : 0;
    if (mp->get(ctx, str_duration, 0, &data, &fcc, &len)) {
        ai->duration = fcc == NUM2 ? *(short *)data : fcc == NUM4 ? *(int *)data :
                       fcc == NUM8 ? *(long long *)data : 0;
        ai->duration = ai->duration / 1000;
    }
    if (mp->get(ctx, str_samplerate, 0, &data, &fcc, &len))
        ai->samplerate = fcc == NUM2 ? *(short *)data : fcc == NUM4 ? *(int *)data : fcc == NUM8 ? *(int *)data : 0;
    if (mp->get(ctx, str_channels, 0, &data, &fcc, &len))
        ai->channels = fcc == NUM2 ? *(unsigned char *)data : fcc == NUM4 ? *(unsigned char *)data :
                       fcc == NUM8 ? *(unsigned char *)data : 0;
    if (mp->get(ctx, str_protected, 0, &data, &fcc, &len))
        ai->prot = fcc == NUM2 ? *(short *)data != 0 : fcc == NUM4 ? *(int *)data != 0 :
                   fcc == NUM8 ? *(long long *)data != 0 : 0;
    else
        ai->prot = 0;
    if (mp->get(ctx, str_fourcc, 0, &data, &fcc, &len)) {
        ai->fourcc[0] = ((unsigned char *)data)[3];
        ai->fourcc[1] = ((unsigned char *)data)[2];
        ai->fourcc[2] = ((unsigned char *)data)[1];
        ai->fourcc[3] = ((unsigned char *)data)[0];
    }
    mp->close(ctx);
    if (0) {
fail:
        s->funcs->close(s);
        return -1;
    }
    s->funcs->close(s);
    return 0;
}
