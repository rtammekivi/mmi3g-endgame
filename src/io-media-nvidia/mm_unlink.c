/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: iofunc_attr_unlock=0x080456d8 iofunc_unlink=0x0804515c strerror=0x080450b4 */
struct mm_class {
    unsigned short size;
    unsigned char ocb_size;
    unsigned char flags;
};

struct mm_object {
    char p0[14];
    unsigned short nlink;
    char p10[0x60 - 0x10];
    int namelen;
    char p64[0x6c - 0x64];
    const struct mm_class *cls;
};

struct mm_unlink_msg {
    char p0[40];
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
    int x58;
    struct mm_unlink_msg *msg;
    void *handle;
    int x64;
};

extern const char msg_unlink_destroy[] __asm__("s_082a13c4");
extern const char msg_unlink_keep[] __asm__("s_082a13e0");
extern const char msg_unlink[] __asm__("s_082a1404");

int iofunc_attr_unlock(void *attr);
int iofunc_unlink(void *ctp, void *msg, void *attr, void *dattr, void *info);
char *strerror(int e);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int mm_resolve(struct mm_resolve *r) __asm__("FUN_0807cb80");
void obj_unlink(struct mm_object *o) __asm__("FUN_0807cdc0");

int mm_unlink(void *ctp, struct mm_unlink_msg *msg, void *handle, void *reserved) __asm__("FUN_0807d100");

int mm_unlink(void *ctp, struct mm_unlink_msg *msg, void *handle, void *reserved)
{
    struct mm_resolve r;
    struct mm_object *dattr;
    struct mm_object *attr;
    int e;

    r.ctp = ctp;
    r.handle = handle;
    r.msg = msg;
    e = mm_resolve(&r);
    if (e == 0) {
        dattr = r.dattr;
        attr = r.attr;
        if (!dattr) {
            iofunc_attr_unlock(attr);
            e = 1;
        } else if (!attr) {
            e = 2;
            goto unlock_dir;
        } else {
            if (attr->cls->flags & 2) {
                e = iofunc_unlink(ctp, msg, attr, dattr, &r.info);
                if (e == 0) {
                    attr->namelen = 0;
                    if (attr->nlink == 0) {
                        io_log(0, 7, msg_unlink_destroy, msg->path);
                        iofunc_attr_unlock(attr);
                        obj_unlink(attr);
                        return 0;
                    }
                }
            } else
                e = 48;
            iofunc_attr_unlock(attr);
        unlock_dir:
            iofunc_attr_unlock(dattr);
        }
    }
    io_log(0, 7, msg_unlink, msg->path, e ? strerror(e) : msg_unlink_keep);
    return e;
}
