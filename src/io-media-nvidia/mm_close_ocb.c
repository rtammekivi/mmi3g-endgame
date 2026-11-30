/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: iofunc_attr_lock=0x080455c4 iofunc_attr_unlock=0x080456d8 iofunc_close_ocb=0x08045114 */
struct mm_class {
    unsigned short size;
    unsigned char ocb_size;
    unsigned char flags;
};

struct mm_object {
    char p0[14];
    unsigned short nlink;
    char p10[0x58 - 0x10];
    struct mm_object *reg;
    int index;
    int unlinked;
    char *name;
    char p68[0x6c - 0x68];
    const struct mm_class *cls;
};

struct mm_ocb {
    struct mm_object *attr;
    char p4[18 - 4];
    unsigned short ioflag;
};

extern const char msg_auto_unlink[] __asm__("s_082a1418");
extern const char msg_close_destroy[] __asm__("s_082a142c");

int iofunc_attr_lock(void *attr);
int iofunc_attr_unlock(void *attr);
int iofunc_close_ocb(void *ctp, void *ocb, void *attr);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
void reader_close(struct mm_ocb *ocb) __asm__("FUN_0807b400");
void obj_unlink(struct mm_object *o) __asm__("FUN_0807cdc0");

int mm_close_ocb(void *ctp, void *reserved, struct mm_ocb *ocb) __asm__("FUN_0807d280");

int mm_close_ocb(void *ctp, void *reserved, struct mm_ocb *ocb)
{
    struct mm_object *attr = ocb->attr;
    struct mm_object *reg = 0;
    int unlink = 0;
    int r;

    if (ocb->ioflag & 0x1000)
        unlink = attr->unlinked != 0;
    iofunc_attr_lock(attr);
    if (attr->cls->flags & 1)
        reader_close(ocb);
    r = iofunc_close_ocb(ctp, ocb, attr);
    if (unlink) {
        reg = attr->reg;
        io_log(reg->name, 7, msg_auto_unlink, attr->name);
        attr->nlink++;
        iofunc_attr_unlock(attr);
        iofunc_attr_lock(reg);
        iofunc_attr_lock(attr);
        attr->unlinked = 0;
        attr->nlink--;
    }
    if (attr->nlink == 0 && attr->unlinked == 0) {
        iofunc_attr_unlock(attr);
        if (!reg) {
            reg = attr->reg;
            iofunc_attr_lock(reg);
        }
        io_log(reg->name, 7, msg_close_destroy, attr->name);
        obj_unlink(attr);
    } else
        iofunc_attr_unlock(attr);
    return r;
}
