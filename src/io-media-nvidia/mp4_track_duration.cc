/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct Mp4Trak {
    char pad[96];
    int (*calc_duration)(Mp4Trak *t, unsigned scale);
    int (*get_duration)(Mp4Trak *t, unsigned *d);
};

int mp4_track_movie(Mp4Trak *t, void **m) __asm__("FUN_0812d200");
int mp4_track_media(Mp4Trak *t, void **m) __asm__("FUN_0812d240");
int mp4_movie_scale(void *m, unsigned *s) __asm__("FUN_0812f7e0");
int mp4_media_scale(void *m, unsigned *s) __asm__("FUN_08131680");
int mp4_movie_fn_0360(void *m, Mp4Trak *t) __asm__("FUN_08130360");

int mp4_track_movie_op(Mp4Trak *t) __asm__("FUN_0812ce80");
int mp4_track_movie_op(Mp4Trak *t)
{
    int err;
    void *movie;
    err = 0;
    if (t == 0) {
        err = -2;
        goto bail;
    }
    err = mp4_track_movie(t, &movie);
    if (err)
        goto bail;
    err = mp4_movie_fn_0360(movie, t);
bail:
    return err;
}

int mp4_track_duration(Mp4Trak *t, unsigned long long *out) __asm__("FUN_0812cec0");
int mp4_track_duration(Mp4Trak *t, unsigned long long *out)
{
    int err;
    void *movie;
    void *media;
    unsigned movie_scale;
    unsigned media_scale;
    unsigned x;
    unsigned d;
    err = 0;
    if (t == 0 || out == 0) {
        err = -2;
        goto bail;
    }
    err = mp4_track_movie(t, &movie);
    if (err)
        goto bail;
    err = mp4_track_media(t, &media);
    if (err)
        goto bail;
    err = mp4_movie_scale(movie, &movie_scale);
    if (err)
        goto bail;
    err = mp4_media_scale(media, &media_scale);
    if (err)
        goto bail;
    err = t->calc_duration(t, movie_scale);
    __asm__("" : : "m"(x));
    if (err)
        goto bail;
    err = t->get_duration(t, &d);
    if (err)
        goto bail;
    *out = d;
bail:
    return err;
}
