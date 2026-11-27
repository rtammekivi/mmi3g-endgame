/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: memset=0x08045954 MmGetResourceValue=0x08086d00 MmIterateFilters=0x08084ce0 MmIterateChannels=0x08084d20 */
struct mm_channel {
    int x0;
    int x4;
    int x8;
    unsigned flags;
    unsigned type;
    unsigned fourcc;
    int x18;
    int x1c;
    int x20;
    int x24;
    int x28;
    int x2c;
    unsigned short x30;
    unsigned short x32;
    char pad[0x450 - 0x34];
    int x450;
};

struct audio_info {
    unsigned char fourcc[4];
    char pad[0x1c];
    int x20;
    int x24;
    long long duration;
    unsigned char x30;
    char pad2[15];
};

struct video_info {
    int x0;
    int x4;
    unsigned short x8;
    unsigned short xa;
    unsigned char fourcc[4];
    char pad[0x1c];
    int x2c;
};

extern const char str_duration[] __asm__("s_082a1b20");

void *memset(void *p, int c, unsigned n);
long long *MmGetResourceValue(void *mm, const char *name);
void *MmIterateFilters(void *mm, void **it);
struct mm_channel *MmIterateChannels(void *f, int dir, void **it);

struct audio_info *mmf_audio_info(void *mm, struct audio_info *o) __asm__("FUN_080816c0");
struct video_info *mmf_video_info(void *mm, struct video_info *o) __asm__("FUN_08081800");

struct audio_info *mmf_audio_info(void *mm, struct audio_info *o)
{
    void *it = 0;
    void *ci;
    void *f;
    struct mm_channel *ch;
    long long *v;

    memset(o, 0, sizeof(*o));
    while ((f = MmIterateFilters(mm, &it)) != 0) {
        ci = 0;
        while ((ch = MmIterateChannels(f, 2, &ci)) != 0) {
            if (!(ch->flags & 1))
                continue;
            if (!(ch->type & 4))
                continue;
            o->fourcc[0] = ch->fourcc >> 24;
            o->fourcc[1] = ch->fourcc >> 16;
            o->fourcc[2] = ch->fourcc >> 8;
            o->fourcc[3] = ch->fourcc;
            o->x20 = ch->x450;
            o->x24 = ch->x20;
            o->x30 = ch->x18;
            v = MmGetResourceValue(mm, str_duration);
            o->duration = v ? *v : 0;
            o->duration = o->duration / 1000;
            return o;
        }
    }
    return 0;
}

struct video_info *mmf_video_info(void *mm, struct video_info *o)
{
    void *it = 0;
    void *ci;
    void *f;
    struct mm_channel *ch;

    *o = (struct video_info){ 0 };
    while ((f = MmIterateFilters(mm, &it)) != 0) {
        ci = 0;
        while ((ch = MmIterateChannels(f, 2, &ci)) != 0) {
            if (!(ch->flags & 1))
                continue;
            if (!(ch->type & 2))
                continue;
            o->fourcc[0] = ch->fourcc >> 24;
            o->fourcc[1] = ch->fourcc >> 16;
            o->fourcc[2] = ch->fourcc >> 8;
            o->fourcc[3] = ch->fourcc;
            o->x2c = ch->x24;
            o->x0 = ch->x18;
            o->x4 = ch->x1c;
            o->x8 = ch->x30;
            o->xa = ch->x32;
            return o;
        }
    }
    return 0;
}
