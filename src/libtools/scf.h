struct SCFCol {
    const char *name;
    int w1;
    const char *str;
    int w3, w4;
};

struct SCF {
    int io, csize, kind8;
    char sep;
    int line, f20, pos, kind28;
    int f32, h36, h40, h44, h48, h52, h56;
    void *f60;
    struct {
        int conv, e4;
        char *msg;
        int e12;
        char star;
        char **keys;
        int nkeys, w92;
        void *p96;
        void *spool;
        char **keys2;
        int nkeys2;
        int cols;
        struct SCFCol *tbl;
        char *wbuf;
        unsigned wcap;
        int e64;
        char *e68;
        int e72;
        unsigned cap;
    } e;
};

extern void internStarRec_PAL_free(void *p);
extern void *internStarRec_PAL_malloc(unsigned n);
extern unsigned StarRec_PAL_strlen(const char *s);
extern void *internStarRec_PAL_realloc(void *p, unsigned n);
extern char *StarRec_PAL_strncpy(char *d, const char *s, unsigned n);
extern char *StarRec_PAL_strcpy(char *d, const char *s);
extern int StarRec_PAL_sprintf(char *d, const char *f, ...);
