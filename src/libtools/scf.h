struct SCFCol {
    int w[5];
};

struct SCF {
    int w0, w4, kind8;
    char sep;
    int f16, f20, pos, kind28;
    int f32, h36, h40, h44, h48, h52, h56, f60;
    struct {
        int conv, e4;
        char *msg;
        int e12;
        char star;
        int k20, k24, w92;
        void *p96;
        int w100[3];
        int cols;
        struct SCFCol *tbl;
        char *wbuf;
    } e;
};

extern char *StarRec_PAL_strcpy(char *d, const char *s);
extern int StarRec_PAL_sprintf(char *d, const char *f, ...);
