/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: strlen=0x08045d20 __stackavail=0x080453d8 strcpy=0x08044fb8 strcat=0x080455a0 */
struct xnode {
    char p0[0x14];
    struct xnode *child;
};

extern const char str_info_xml[] __asm__("s_082a17f0");

unsigned strlen(const char *s);
unsigned __stackavail(void);
char *strcpy(char *d, const char *s);
char *strcat(char *d, const char *s);
void xnode_clear(struct xnode *n) __asm__("FUN_0807f1c0");
void xnode_free(struct xnode *n) __asm__("FUN_0807f2c0");
struct xnode *xdoc_load(const char *path) __asm__("FUN_08080260");

struct xnode *xdoc_load_info(const char *dir) __asm__("FUN_080802c0");
void xnode_destroy(struct xnode *n) __asm__("FUN_080803a0");
void xnode_clear_children(struct xnode *n) __asm__("FUN_080803c0");

#define alloca(s) ((((s) + 3) & ~3) < __stackavail() ? __builtin_alloca(s) : 0)

struct xnode *xdoc_load_info(const char *dir)
{
    char *path;

    if (dir == 0)
        return 0;
    path = alloca(strlen(dir) + 20);
    if (path == 0)
        return 0;
    strcpy(path, dir);
    strcat(path, str_info_xml);
    return xdoc_load(path);
}

void xnode_destroy(struct xnode *n)
{
    xnode_free(n);
}

void xnode_clear_children(struct xnode *n)
{
    while (n->child)
        xnode_clear(n->child);
}
