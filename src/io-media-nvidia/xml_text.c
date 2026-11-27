/* asmtree-cflags: -gcc=2.95 -O1 */
struct xnode;

void xnode_free(struct xnode *n) __asm__("FUN_0807f2c0");
struct xnode *xnode_add_element(struct xnode *p, const char *name, int n) __asm__("FUN_0807f9a0");

int xnode_add_text(struct xnode *p, const char *s, int n) __asm__("FUN_0807fb00");

struct xnode *xnode_add_text_element(struct xnode *p, const char *name, const char *s, int n) __asm__("FUN_0807fbe0");

struct xnode *xnode_add_text_element(struct xnode *p, const char *name, const char *s, int n)
{
    struct xnode *e = xnode_add_element(p, name, 0);

    if (e && s && xnode_add_text(e, s, n) == -1) {
        xnode_free(e);
        e = 0;
    }
    return e;
}
