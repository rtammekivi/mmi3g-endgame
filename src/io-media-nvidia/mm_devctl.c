/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: memset=0x08045954 iofunc_devctl_default=0x08045084 */
struct dcmd_ent {
    unsigned dcmd;
    const char *name;
    int (*fn)();
    unsigned char ops_off;
    unsigned char fn_off;
    unsigned char flags;
    unsigned char cp_off;
    int (*fn2)();
};

struct dcmd_tab {
    struct dcmd_ent *ents;
    unsigned count;
};

struct mm_err {
    long long a;
    long long b;
};

struct mm_srv {
    char pad[0x140];
    unsigned msg_max;
};

struct mm_class {
    unsigned short size;
    unsigned char x2;
    unsigned char flags;
};

struct mm_type {
    const char *name;
};

struct mm_reg {
    char pad[0x80];
    struct mm_type *type;
};

struct mm_ocb;

struct mm_obj {
    struct mm_srv *srv;
    char pad[0x58 - 4];
    struct mm_reg *reg;
    char pad1[0x64 - 0x5c];
    const char *name;
    char pad2[0x6c - 0x68];
    const struct mm_class *cls;
    struct mm_ocb *cur;
    int x74;
    char mutex[8];
    char pad3[0xac - 0x80];
    struct mm_type *cp;
};

struct mm_ocb {
    struct mm_obj *attr;
    int ioflag;
    long long offset;
    unsigned short sflag;
    unsigned short flags;
    int x14;
    struct mm_err err;
};

struct dev_msg {
    short type;
    short combine_len;
    unsigned dcmd;
    unsigned nbytes;
    int zero;
    char data[1];
};

struct dev_ctp {
    char pad[0x54];
    void *iov_base;
    unsigned iov_len;
};

#define dcmd_tables ((struct dcmd_tab *)0x082a0d20)
#define unsupported_err (*(const struct mm_err *)0x082a0ec8)

extern const struct mm_err unset_err __asm__("d_082a0e80");
extern const char msg_invalid_dcmd[] __asm__("s_082a0d58");
extern const char msg_too_long[] __asm__("s_082a0d78");
extern const char msg_bad_length[] __asm__("s_082a0dac");
extern const char msg_not_terminated[] __asm__("s_082a0dd8");
extern const char msg_error_pending[] __asm__("s_082a0e08");
extern const char msg_error_success[] __asm__("s_082a0e44");
extern const char msg_no_error[] __asm__("s_082a0e90");
extern const char msg_graph_unsupported[] __asm__("s_082a0ed8");
extern const char msg_graph_call[] __asm__("s_082a0efc");
extern const char msg_returning[] __asm__("s_082a0f20");
extern const char msg_cp_unsupported[] __asm__("s_082a0f38");
extern const char msg_this_cp_unsupported[] __asm__("s_082a0f60");
extern const char msg_cp_call[] __asm__("s_082a0f8c");

void *memset(void *d, int c, unsigned n);
int iofunc_devctl_default(struct dev_ctp *ctp, struct dev_msg *msg, struct mm_ocb *ocb);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
void obj_lock(void *m) __asm__("FUN_0807ba00");
void obj_unlock(void *m) __asm__("FUN_0807ba40");

struct dcmd_ent *dcmd_lookup(const char *mod, struct dev_msg *msg, struct mm_ocb *ocb) __asm__("FUN_0807a580");
unsigned dcmd_reply_init(struct dev_msg *msg, struct dcmd_ent *e) __asm__("FUN_0807a700");
int dcmd_result(struct dev_ctp *ctp, struct dev_msg *msg, int r, const char *mod, struct dcmd_ent *e, struct mm_ocb *ocb) __asm__("FUN_0807a760");
int dcmd_unsupported(struct mm_ocb *ocb) __asm__("FUN_0807a840");
int graph_devctl(struct dev_ctp *ctp, struct dev_msg *msg, struct mm_ocb *ocb, struct mm_obj *o) __asm__("FUN_0807a880");
int ctrl_devctl(struct dev_ctp *ctp, struct dev_msg *msg, struct mm_ocb *ocb, struct mm_obj *o) __asm__("FUN_0807aa00");
int io_devctl(struct dev_ctp *ctp, struct dev_msg *msg, struct mm_ocb *ocb) __asm__("FUN_0807ab60");

struct dcmd_ent *dcmd_lookup(const char *mod, struct dev_msg *msg, struct mm_ocb *ocb)
{
    unsigned dcmd = msg->dcmd;
    unsigned cls = ((dcmd & 0xffff) ^ 0xf00) >> 5;
    unsigned idx;
    struct dcmd_tab *tab;
    struct dcmd_ent *e;
    unsigned len;
    unsigned max;

    if (cls <= 6) {
        tab = &dcmd_tables[cls];
        idx = dcmd & 31;
        if (idx < tab->count && dcmd == (e = &tab->ents[idx])->dcmd)
            goto found;
        io_log(mod, 3, msg_invalid_dcmd, dcmd);
    }
    goto fail;
found:
    len = msg->nbytes;
    max = ocb->attr->srv->msg_max - 16;
    if (len > max) {
        io_log(mod, 3, msg_too_long, len, e->name, max);
        goto fail;
    }
    if (!(e->flags & 1)) {
        if (len != (dcmd << 2) >> 18) {
            io_log(mod, 3, msg_bad_length, len, e->name);
            goto fail;
        }
    } else if (e->flags & 2) {
        char *p = msg->data;

        if (len == 0 || p[len - 1]) {
            io_log(mod, 3, msg_not_terminated, e->name);
            return 0;
        }
    }
    if (!(e->flags & 16) && (ocb->flags & 0x2000)) {
        ocb->flags &= ~0x2000;
        io_log(mod, 6, msg_error_pending, e->name);
    }
    return e;
fail:
    return 0;
}

unsigned dcmd_reply_init(struct dev_msg *msg, struct dcmd_ent *e)
{
    unsigned n = msg->nbytes;
    unsigned dcmd = msg->dcmd;

    memset(msg, 0, e->flags & 4 ? n + 16 : 16);
    if (dcmd & 0x40000000)
        msg->nbytes = n;
    return n;
}

int dcmd_result(struct dev_ctp *ctp, struct dev_msg *msg, int r, const char *mod, struct dcmd_ent *e, struct mm_ocb *ocb)
{
    if (r == 0) {
        ctp->iov_base = msg;
        ctp->iov_len = msg->nbytes + 16;
        r = -1;
        if (!(e->flags & 16) && (ocb->flags & 0x2000)) {
            io_log(mod, 6, msg_error_success, e->name);
            ocb->flags &= ~0x2000;
        }
    } else if (!(e->flags & 8) || r == 5) {
        if (!(ocb->flags & 0x2000)) {
            ocb->flags |= 0x2000;
            ocb->err = unset_err;
            io_log(mod, 6, msg_no_error, e->name, r);
        }
        r = 5;
    }
    return r;
}

int dcmd_unsupported(struct mm_ocb *ocb)
{
    ocb->flags |= 0x2000;
    ocb->err = unsupported_err;
    return 5;
}

int graph_devctl(struct dev_ctp *ctp, struct dev_msg *msg, struct mm_ocb *ocb, struct mm_obj *o)
{
    struct mm_type *t = o->reg->type;
    struct dcmd_ent *e = dcmd_lookup(t->name, msg, ocb);
    void *ops;
    unsigned n;
    int r;

    if (e == 0 || e->ops_off == 1)
        return 22;
    if (e->ops_off == 0)
        ops = 0;
    else if ((ops = *(void **)((char *)t + e->ops_off)) == 0 || *(void **)((char *)ops + e->fn_off) == 0) {
        io_log(t->name, 6, msg_graph_unsupported, e->name);
        return dcmd_unsupported(ocb);
    }
    n = dcmd_reply_init(msg, e);
    obj_lock(o->mutex);
    io_log(t->name, 7, msg_graph_call, e->name);
    o->cur = ocb;
    r = e->fn(ctp, msg, n, o, ops);
    o->cur = 0;
    obj_unlock(o->mutex);
    r = dcmd_result(ctp, msg, r, t->name, e, ocb);
    io_log(t->name, 7, msg_returning, e->name, r < 0 ? 0 : r);
    return r;
}

int ctrl_devctl(struct dev_ctp *ctp, struct dev_msg *msg, struct mm_ocb *ocb, struct mm_obj *o)
{
    struct mm_type *t = o->cp;
    struct dcmd_ent *e = dcmd_lookup(o->name, msg, ocb);
    unsigned n;
    int r;

    if (e == 0)
        return 22;
    if (e->fn2 == 0) {
        io_log(t->name, 4, msg_cp_unsupported, e->name);
        return dcmd_unsupported(ocb);
    }
    if (e->cp_off && *(void **)((char *)t + e->cp_off) == 0) {
        io_log(t->name, 6, msg_this_cp_unsupported, e->name);
        return dcmd_unsupported(ocb);
    }
    n = dcmd_reply_init(msg, e);
    obj_lock(o->mutex);
    io_log(t->name, 7, msg_cp_call, e->name);
    o->cur = ocb;
    r = e->fn2(ctp, msg, n, o, t);
    o->cur = 0;
    obj_unlock(o->mutex);
    r = dcmd_result(ctp, msg, r, t->name, e, ocb);
    io_log(t->name, 7, msg_returning, e->name, r < 0 ? 0 : r);
    return r;
}

int io_devctl(struct dev_ctp *ctp, struct dev_msg *msg, struct mm_ocb *ocb)
{
    int r = iofunc_devctl_default(ctp, msg, ocb);
    struct mm_obj *o;

    if (r != (int)0x80000001)
        return r;
    o = ocb->attr;
    if (o->cls->flags & 4)
        r = graph_devctl(ctp, msg, ocb, o);
    else if (o->cls->flags & 8)
        r = ctrl_devctl(ctp, msg, ocb, o);
    else
        r = 89;
    return r;
}
