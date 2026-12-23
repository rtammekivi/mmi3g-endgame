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
extern int StarRecUniConv_UTF8ToX(int conv, const char *s, char **out, unsigned *len);
extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern void *StarRec_PAL_memset(void *d, int c, unsigned n);
extern int StarRec_IoLinePut(int io, const char *s, int *out);
extern int StarRec_IoLinePutUTF16(int io, const char *s, int *out);
extern int StarRec_IoLinePutUTF32(int io, const char *s, int *out);
extern void *StarRec_PAL_memcpy(void *d, const void *s, unsigned n);
extern const char *stringpool_add(void *p, const char *s);
extern char *StarRec_PAL_strcat(char *d, const char *s);
extern int StarRecUniConv_CharsetWidth(int conv, unsigned short *w);
extern int StarRec_IoFormatSetCharSize(int io, int size);
extern int StarRec_IoFormatWriteBOM(int io, int on);
extern int StarRec_IoHeaderSet(int io, int a, int b, int c, const char *enc, const char *s);
extern int StarRecUniConv_Init(int *conv, const char *enc, void *tab, int f, int e);
extern int StarRecUniConv_Deinit(void *p);
