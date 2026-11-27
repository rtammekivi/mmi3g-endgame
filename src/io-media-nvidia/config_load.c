/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: fgets=0x08045234 fopen=0x08045930 fclose=0x08045990 strlen=0x08045d20 memchr=0x0804566c memcpy=0x0804524c */
struct node;

struct cfg_src {
    const char *name;
    char *(*read)(struct cfg_src *src);
    void *arg;
    int line;
    int x10;
    char buf[0x800];
};

extern const char str_mode_r[] __asm__("s_082a1348");
extern const char str_builtin[] __asm__("s_082a134c");

char *fgets(char *buf, int n, void *f);
void *fopen(const char *path, const char *mode);
int fclose(void *f);
unsigned strlen(const char *s);
void *memchr(const void *s, int c, unsigned n);
void *memcpy(void *d, const void *s, unsigned n);
struct node *config_parse(struct cfg_src *src, struct node *parent) __asm__("FUN_0807c660");

char *read_file_line(struct cfg_src *src) __asm__("FUN_0807c980");
struct node *config_load_file(const char *path, int flags) __asm__("FUN_0807c9c0");
char *read_text_line(struct cfg_src *src) __asm__("FUN_0807ca40");
struct node *config_load_text(const char *text, int flags) __asm__("FUN_0807cac0");

char *read_file_line(struct cfg_src *src)
{
    void *f = src->arg;

    return fgets(src->buf, sizeof(src->buf), f);
}

struct node *config_load_file(const char *path, int flags)
{
    struct cfg_src src;
    void *fp;
    struct node *r;

    src.name = path;
    src.line = 0;
    src.x10 = 0;
    src.read = read_file_line;
    fp = fopen(path, str_mode_r);
    if (fp == 0)
        r = 0;
    else {
        src.arg = fp;
        r = config_parse(&src, 0);
        fclose(fp);
    }
    return r;
}

char *read_text_line(struct cfg_src *src)
{
    char *s = src->arg;
    unsigned n;
    char *e;

    n = strlen(s);
    if (n == 0)
        return 0;
    if (n > sizeof(src->buf) - 1)
        n = sizeof(src->buf) - 1;
    e = memchr(s, '\n', n);
    if (e)
        n = e - s + 1;
    memcpy(src->buf, s, n);
    src->buf[n] = 0;
    src->arg = s + n;
    return src->buf;
}

struct node *config_load_text(const char *text, int flags)
{
    struct cfg_src src;

    src.name = str_builtin;
    src.line = 0;
    src.x10 = 0;
    src.read = read_text_line;
    src.arg = (void *)text;
    return config_parse(&src, 0);
}
