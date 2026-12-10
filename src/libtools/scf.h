struct SCFCol {
    int w[5];
};

struct SCF {
    int io, w4, kind8;
    char sep;
    int f16, f20, pos, kind28;
    int f32, h36, h40, h44, h48, h52, h56;
    void *f60;
    struct {
        int conv, e4;
        char *msg;
        int e12;
        char star;
        int k20, k24, w92;
        void *p96;
        void *spool;
        void *buf40;
        int e44;
        int cols;
        struct SCFCol *tbl;
        char *wbuf;
        int e60, e64;
        void *e68;
    } e;
};

extern void internStarRec_PAL_free(void *p);
extern char *StarRec_PAL_strcpy(char *d, const char *s);
extern int StarRec_PAL_sprintf(char *d, const char *f, ...);
