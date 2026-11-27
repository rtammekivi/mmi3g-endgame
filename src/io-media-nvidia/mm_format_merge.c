/* asmtree-cflags: -gcc=2.95 -O2 */
struct mm_port {
    char pad[0x408];
    int type;
    int size;
    unsigned flags;
    unsigned caps;
    unsigned mode;
    void *alloc;
    void *mem;
};

struct mm_req {
    int pad[2];
    int type;
    int size;
    unsigned flags;
    unsigned caps;
    unsigned mode;
    void *alloc;
    void *mem;
};

int port_merge(struct mm_port *p, struct mm_req *q) __asm__("FUN_08085640");

int port_merge(struct mm_port *p, struct mm_req *q)
{
    if (p == 0 || q == 0)
        return 22;
    if (p->size > q->size)
        q->size = p->size;
    if (p->type != q->type) {
        if (!(q->flags & 1))
            return 0xfa5;
        q->type = p->type;
    }
    q->flags |= p->flags;
    if (p->caps != q->caps)
        q->caps |= p->caps;
    if (p->mode != q->mode) {
        if (p->mode & 1)
            q->mode &= ~2;
        if ((p->mode & 16) && q->mem == 0)
            q->mem = p->mem;
        else if (q->mem)
            goto bad;
    }
    if (p->alloc && q->alloc == 0)
        q->alloc = p->alloc;
    else if (p->alloc) {
    bad:
        return 0xfa6;
    }
    q->mode |= p->mode;
    return 0;
}
