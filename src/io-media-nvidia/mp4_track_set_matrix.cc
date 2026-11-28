/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct Mp4Matrix {
    unsigned v[9];
};

struct Mp4Trak {
    char pad[104];
    int (*set_matrix)(Mp4Trak *t, unsigned *m);
};

int mp4_track_set_matrix(Mp4Trak *t, Mp4Matrix *matrix) __asm__("FUN_0812cf80");
int mp4_track_set_matrix(Mp4Trak *t, Mp4Matrix *matrix)
{
    Mp4Matrix m;
    if (t == 0)
        return -2;
    if (matrix == 0) {
        m.v[0] = 0x10000;
        m.v[1] = 0;
        m.v[2] = 0;
        m.v[3] = 0;
        m.v[4] = 0x10000;
        m.v[5] = 0;
        m.v[6] = 0;
        m.v[7] = 0;
        m.v[8] = 0x40000000;
    } else
        m = *matrix;
    return t->set_matrix(t, m.v);
}
