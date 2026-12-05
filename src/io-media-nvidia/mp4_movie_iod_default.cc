/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
int mp4_movie_iod(void *m, void *sl, void **h) __asm__("FUN_0812fcc0");
int mp4_movie_iod_default(void *m, void **h) __asm__("FUN_08130de0");
int mp4_movie_iod_default(void *m, void **h)
{
    return mp4_movie_iod(m, 0, h);
}
