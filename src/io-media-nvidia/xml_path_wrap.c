/* asmtree-cflags: -gcc=2.95 -O1 */
struct xnode;

struct xnode *xnode_add_element(struct xnode *p, const char *name, int n) __asm__("FUN_0807f9a0");
struct xnode *xnode_path(struct xnode *p, const char *path, int create) __asm__("FUN_08080ce0");

struct xnode *xnode_path_create(struct xnode *p, const char *path) __asm__("FUN_08080dc0");
struct xnode *xnode_new_child(struct xnode *p, const char *name) __asm__("FUN_08080de0");
struct xnode *xnode_path_find(struct xnode *p, const char *path) __asm__("FUN_08080e20");

struct xnode *xnode_path_create(struct xnode *p, const char *path)
{
    return xnode_path(p, path, 1);
}

struct xnode *xnode_new_child(struct xnode *p, const char *name)
{
    struct xnode *e = xnode_add_element(p, name, 0);

    if (e)
        return e;
    return 0;
}

struct xnode *xnode_path_find(struct xnode *p, const char *path)
{
    return xnode_path(p, path, 0);
}
