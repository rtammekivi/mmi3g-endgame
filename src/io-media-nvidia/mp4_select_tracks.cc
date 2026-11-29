/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
int mp4_track_count(void *f, unsigned *n) __asm__("FUN_0812f700");
int mp4_get_track(void *f, unsigned i, void **t) __asm__("FUN_0812fe20");
int mp4_track_enabled(void *t, int *e) __asm__("FUN_0812d740");
int mp4_track_media(void *t, void **m) __asm__("FUN_0812d240");
int mp4_media_handler(void *m, unsigned *type, int x) __asm__("FUN_08132760");
int mp4_track_ref_count(void *t, unsigned ref, unsigned *n) __asm__("FUN_0812d160");
int mp4_track_ref(void *t, unsigned ref, unsigned j, void **r) __asm__("FUN_0812d0a0");

int mp4_select_tracks(void *f, unsigned *ids, unsigned char *count) __asm__("FUN_08122080");
int mp4_select_tracks(void *f, unsigned *ids, unsigned char *count)
{
    unsigned n;
    void *cur = 0;
    unsigned i;
    if (__builtin_expect(mp4_track_count(f, &n) != 0, 0))
        return 0x8000000a;
    for (i = 1; i <= n; i++) {
        int en = 0;
        if (mp4_get_track(f, i, &cur) != 0)
            return 0x8000000a;
        if (mp4_track_enabled(cur, &en) != 0)
            return 0x8000000a;
        if (en) {
            void *m;
            unsigned type;
            unsigned deps = 0;
            if (mp4_track_media(cur, &m) != 0)
                return 0x8000000a;
            if (mp4_media_handler(m, &type, 0) != 0)
                return 0x8000000a;
            if (mp4_track_ref_count(cur, 0x64706e64, &deps) != 0)
                return 0x8000000a;
            if ((type == 0x736f756e || type == 0x76696465) && deps == 0)
                ids[(*count)++] = i;
        }
    }
    if (*count) {
        do {
            for (i = 1; i <= n; i++) {
                void *t;
                int en = 0;
                if (mp4_get_track(f, i, &t) != 0)
                    return 0x8000000a;
                if (mp4_track_enabled(t, &en) != 0)
                    return 0x8000000a;
                if (en) {
                    void *m;
                    unsigned type;
                    if (mp4_track_media(t, &m) != 0)
                        return 0x8000000a;
                    if (mp4_media_handler(m, &type, 0) != 0)
                        return 0x8000000a;
                    if (type == 0x736f756e || type == 0x76696465) {
                        unsigned deps = 0;
                        if (mp4_track_ref_count(t, 0x64706e64, &deps) != 0)
                            return 0x8000000a;
                        for (unsigned j = 1; j <= deps; j++) {
                            void *r;
                            if (mp4_track_ref(t, 0x64706e64, j, &r) != 0)
                                return 0x8000000a;
                            if (r == cur) {
                                ids[(*count)++] = i;
                                cur = t;
                                break;
                            }
                        }
                    }
                }
            }
        } while (i < n);
    }
    return 0;
}
