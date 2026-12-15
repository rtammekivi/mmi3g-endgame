typedef struct {
    char *str;
} dynstring_t;

struct Gdm {
    void *f0;
    void *parser;
    void *f8;
    void *f12;
    int f16;
    void *f20;
    dynstring_t *err;
};

int dynstring_append(dynstring_t *ds, const char *fmt, ...);
int dynstring_reset(dynstring_t *ds);
