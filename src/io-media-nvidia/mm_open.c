/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: iofunc_open=0x08045d68 iofunc_attr_lock=0x080455c4 iofunc_attr_unlock=0x080456d8 iofunc_ocb_attach=0x0804584c strerror=0x080450b4 */
struct mm_resolve;
struct mm_connect_msg;

struct mm_class {
    unsigned short size;
    unsigned char x2;
    unsigned char flags;
    int (*create)(struct mm_resolve *r, struct mm_connect_msg *msg);
};

struct mm_object {
    char p0[0x4c];
    unsigned mode;
    char p50[0x6c - 0x50];
    struct mm_class *cls;
};

struct mm_connect_msg {
    short type;
    unsigned short subtype;
    char p4[20 - 4];
    int ioflag;
    char p18[36 - 24];
    unsigned char eflag;
    char p25[40 - 37];
    char path[1];
};

struct mm_client_info {
    int d[19];
};

struct mm_resolve {
    void *ctp;
    struct mm_client_info info;
    struct mm_object *dattr;
    struct mm_object *attr;
    const char *name;
    struct mm_connect_msg *msg;
    char *handle;
    int namelen;
};

extern const char msg_open[] __asm__("s_082a1358");
extern const char msg_open_errno[] __asm__("s_082a1364");
extern const char msg_open_enotsup[] __asm__("s_082a1388");
extern const char str_success[] __asm__("s_082a13a8");
extern const char msg_open_result[] __asm__("s_082a13b0");

int iofunc_open(void *ctp, struct mm_connect_msg *msg, struct mm_object *attr, struct mm_object *dattr,
                struct mm_client_info *info);
int iofunc_attr_lock(struct mm_object *attr);
int iofunc_attr_unlock(struct mm_object *attr);
int iofunc_ocb_attach(void *ctp, struct mm_connect_msg *msg, void *ocb, struct mm_object *attr, void *funcs);
char *strerror(int err);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int mm_resolve(struct mm_resolve *r) __asm__("FUN_0807cb80");
void obj_unlink(struct mm_object *o) __asm__("FUN_0807cdc0");
void *ocb_calloc(void *ctp, struct mm_object *attr) __asm__("FUN_0807cd40");
void ocb_free(void *ocb) __asm__("FUN_0807cda0");
void reader_init(void *ocb, int ioflag) __asm__("FUN_0807b3a0");

int mm_open(void *ctp, struct mm_connect_msg *msg, char *handle) __asm__("FUN_0807ce20");

int mm_open(void *ctp, struct mm_connect_msg *msg, char *handle)
{
    struct mm_resolve r;
    struct mm_object *dattr;
    struct mm_object *attr;
    void *ocb;
    int err;

    r.ctp = ctp;
    r.handle = handle;
    r.msg = msg;
    io_log(0, 7, msg_open, msg->path);
    err = mm_resolve(&r);
    if (err)
        goto out;
    dattr = r.dattr;
    attr = r.attr;
    if (attr) {
        if ((msg->eflag & 1) && (attr->mode & 0xf000) != 0x4000)
            err = 20;
        else
            err = iofunc_open(ctp, msg, attr, 0, &r.info);
    } else {
        err = iofunc_open(ctp, msg, 0, dattr, &r.info);
        if (err) {
            io_log(0, 7, msg_open_errno, msg->path, msg->subtype, err);
            iofunc_attr_unlock(dattr);
            return err;
        }
        if (dattr->cls->create == 0) {
            iofunc_attr_unlock(dattr);
            io_log(0, 7, msg_open_enotsup, msg->path, msg->subtype);
            return 48;
        }
        err = dattr->cls->create(&r, msg);
        if (err == 0) {
            attr = r.attr;
            iofunc_attr_lock(attr);
        }
    }
    if (err == 0) {
        ocb = ocb_calloc(ctp, attr);
        if (ocb == 0)
            err = 12;
        else {
            err = iofunc_ocb_attach(ctp, msg, ocb, attr, handle + 0xc0);
            if (err)
                ocb_free(ocb);
            else if (attr->cls->flags & 1)
                reader_init(ocb, msg->ioflag);
        }
    }
    if (attr) {
        if (err == 0 || r.attr)
            iofunc_attr_unlock(attr);
        else {
            iofunc_attr_unlock(attr);
            obj_unlink(attr);
            dattr = 0;
        }
    }
    if (dattr)
        iofunc_attr_unlock(dattr);
out:
    io_log(0, 6, msg_open_result, msg->path, err ? strerror(err) : str_success);
    return err;
}
