/* asmtree-cflags: -gcc=2.95 -O1 */
struct xnode {
    char p0[0x14];
    struct xnode *child;
};

void xnode_clear(struct xnode *n) __asm__("FUN_0807f1c0");
void xnode_free(struct xnode *n) __asm__("FUN_0807f2c0");

void xnode_destroy(struct xnode *n) __asm__("FUN_080803a0");
void xnode_clear_children(struct xnode *n) __asm__("FUN_080803c0");

void xnode_destroy(struct xnode *n)
{
    xnode_free(n);
}

void xnode_clear_children(struct xnode *n)
{
    while (n->child)
        xnode_clear(n->child);
}
