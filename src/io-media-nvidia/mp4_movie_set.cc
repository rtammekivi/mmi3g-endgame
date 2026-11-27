/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned u32;

struct Mp4MoovAtom {
    char pad[120];
    int (*set_time_scale)(Mp4MoovAtom *m, u32 v);
    void *x124;
    int (*set_volume)(Mp4MoovAtom *m, short v);
};

struct Mp4Movie {
    u32 refs;
    void *x4;
    void *stream;
    Mp4MoovAtom *moov;
};

int mp4_movie_set_time_scale(Mp4Movie *movie, u32 v) __asm__("FUN_08130e00");
int mp4_movie_set_time_scale(Mp4Movie *movie, u32 v)
{
    int err;
    Mp4MoovAtom *moov;
    err = 0;
    if (movie == 0) {
        err = -2;
        goto bail;
    }
    moov = movie->moov;
    err = moov->set_time_scale(moov, v);
bail:
    return err;
}

int mp4_movie_set_volume(Mp4Movie *movie, short v) __asm__("FUN_08130e20");
int mp4_movie_set_volume(Mp4Movie *movie, short v)
{
    int err;
    Mp4MoovAtom *moov;
    err = 0;
    if (movie == 0) {
        err = -2;
        goto bail;
    }
    moov = movie->moov;
    err = moov->set_volume(moov, v);
bail:
    return err;
}
