/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

typedef struct gs_Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    struct gs_Atom *super;
    void *create_from;
    void *get_name;
    int (*serialize)(struct gs_Atom *self, char *buf);
    int (*calc_size)(struct gs_Atom *self);
    void (*destroy)(struct gs_Atom *self);
} gs_Atom;

typedef struct gs_Moov {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    struct gs_Atom *super;
    void *create_from;
    void *get_name;
    int (*serialize)(struct gs_Atom *self, char *buf);
    int (*calc_size)(struct gs_Atom *self);
    void (*destroy)(struct gs_Atom *self);
    char pad68[68];
    int (*mdat_moved)(struct gs_Moov *self, u32 offset);
} gs_Moov;

typedef struct gs_Movie {
    char pad[12];
    gs_Moov *moov;
    gs_Atom *mdat;
} gs_Movie;

typedef struct gs_FILE gs_FILE;

extern const char s_082bc2e4[] __asm__("s_082bc2e4");
extern const char s_082bc2e8[] __asm__("s_082bc2e8");
extern const char gs_ftyp_header[] __asm__("d_0837a4ac");

int mp4_movie_create_descriptors(gs_Movie *m) __asm__("FUN_08130300");
int mp4_mdat_finish(gs_Atom *mdat) __asm__("FUN_08221900");
int mp4_new_handle(u32 size, char ***h) __asm__("FUN_081346c0");
int mp4_set_handle_size(char **h, u32 size) __asm__("FUN_08134760");
int mp4_get_handle_size(char **h, u32 *size) __asm__("FUN_081348a0");
int mp4_dispose_handle(char **h) __asm__("FUN_081348e0");
gs_FILE *gs_fopen(const char *name, const char *mode) __asm__("FUN_08224480");
u64 gs_fwrite(const void *p, u64 size, u64 n, gs_FILE *fp) __asm__("FUN_082244c0");
int gs_fclose(gs_FILE *fp) __asm__("FUN_082244e0");

int gs_movie_into_handle(gs_Movie *movie, char **movie_h, u32 prepend_size) __asm__("FUN_082245a0");
int gs_movie_into_handle(gs_Movie *movie, char **movie_h, u32 prepend_size)
{
    int err;
    gs_Moov *moov;
    gs_Atom *mdat;
    if (movie == 0 || movie_h == 0) {
        err = -2;
        goto bail;
    }
    err = mp4_movie_create_descriptors(movie);
    if (err)
        goto bail;
    moov = movie->moov;
    err = moov->calc_size((gs_Atom *)moov);
    if (err)
        goto bail;
    mdat = movie->mdat;
    err = mdat->calc_size(mdat);
    if (err)
        goto bail;
    err = moov->mdat_moved(moov, moov->size + prepend_size + 8);
    if (err)
        goto bail;
    err = mp4_set_handle_size(movie_h, moov->size + mdat->size);
    if (err)
        goto bail;
    err = moov->serialize((gs_Atom *)moov, *movie_h);
    if (err)
        goto bail;
    err = mdat->serialize(mdat, *movie_h + moov->size);
bail:
    return err;
}

int gs_movie_write_file(gs_Movie *movie, const char *filename) __asm__("FUN_08224640");
int gs_movie_write_file(gs_Movie *movie, const char *filename)
{
    int err;
    u32 handle_size;
    char **movie_h;
    gs_FILE *fd;
    err = -2;
    movie_h = 0;
    fd = 0;
    if (movie == 0 || filename == 0)
        goto bail;
    fd = gs_fopen(filename, s_082bc2e4);
    if (fd == 0) {
        err = -4;
        goto bail;
    }
    gs_fwrite(gs_ftyp_header, 1, 24, fd);
    err = mp4_new_handle(0, &movie_h);
    if (err)
        goto bail;
    err = gs_movie_into_handle(movie, movie_h, 24);
    if (err)
        goto bail;
    err = mp4_get_handle_size(movie_h, &handle_size);
    if (err)
        goto bail;
    if (gs_fwrite(*movie_h, 1, handle_size, fd) != handle_size)
        err = -4;
bail:
    if (movie_h) {
        mp4_dispose_handle(movie_h);
        movie_h = 0;
    }
    if (fd)
        gs_fclose(fd);
    return err;
}

int gs_moov_into_handle(gs_Movie *movie, char **movie_h, u32 prepend_size) __asm__("FUN_08224760");
int gs_moov_into_handle(gs_Movie *movie, char **movie_h, u32 prepend_size)
{
    int err;
    gs_Moov *moov;
    if (movie == 0 || movie_h == 0) {
        err = -2;
        goto bail;
    }
    err = mp4_movie_create_descriptors(movie);
    if (err)
        goto bail;
    moov = movie->moov;
    err = moov->calc_size((gs_Atom *)moov);
    if (err)
        goto bail;
    err = moov->mdat_moved(moov, prepend_size + 8);
    if (err)
        goto bail;
    err = mp4_set_handle_size(movie_h, moov->size);
    if (err)
        goto bail;
    err = moov->serialize((gs_Atom *)moov, *movie_h);
bail:
    return err;
}

int gs_movie_append_file(gs_Movie *movie, const char *filename) __asm__("FUN_082247e0");
int gs_movie_append_file(gs_Movie *movie, const char *filename)
{
    int err;
    u32 handle_size;
    char **movie_h;
    gs_FILE *fd;
    gs_Atom *mdat;
    movie_h = 0;
    fd = 0;
    err = -2;
    if (movie == 0 || filename == 0)
        goto bail;
    mdat = movie->mdat;
    mp4_mdat_finish(mdat);
    err = mdat->calc_size(mdat);
    if (err)
        goto bail;
    fd = gs_fopen(filename, s_082bc2e8);
    if (fd == 0) {
        err = -4;
        goto bail;
    }
    err = mp4_new_handle(0, &movie_h);
    if (err)
        goto bail;
    err = gs_moov_into_handle(movie, movie_h, 24);
    if (err)
        goto bail;
    err = mp4_get_handle_size(movie_h, &handle_size);
    if (err)
        goto bail;
    if (gs_fwrite(*movie_h, 1, handle_size, fd) != handle_size)
        err = -4;
bail:
    if (movie_h) {
        mp4_dispose_handle(movie_h);
        movie_h = 0;
    }
    if (fd)
        gs_fclose(fd);
    return err;
}
