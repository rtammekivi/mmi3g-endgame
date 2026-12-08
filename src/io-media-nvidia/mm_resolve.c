/* asmtree-cflags: -gcc=2.95 -O1 -fcse-follow-jumps */
/* asmtree-syms: iofunc_client_info=0x08045e40 iofunc_check_access=0x08045180 iofunc_attr_lock=0x080455c4 iofunc_attr_unlock=0x080456d8 memchr=0x0804566c */
struct mm_object {
    char p0[0x4c];
    unsigned mode;
};

struct mm_connect_msg {
    char p0[20];
    int ioflag;
    char p18[34 - 24];
    unsigned short path_len;
    char p24[40 - 36];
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

int iofunc_client_info(void *ctp, int ioflag, struct mm_client_info *info);
int iofunc_check_access(void *ctp, void *attr, unsigned mode, struct mm_client_info *info);
int iofunc_attr_lock(void *attr);
int iofunc_attr_unlock(void *attr);
void *memchr(const void *s, int c, unsigned n);
struct mm_object *obj_lookup(struct mm_object *dir, const char *name, unsigned len) __asm__("FUN_0807cb00");

int mm_resolve(struct mm_resolve *r) __asm__("FUN_0807cb80");

int mm_resolve(struct mm_resolve *r)
{
    struct mm_object *dir = (struct mm_object *)(r->handle + 24);
    register const char *path __asm__("r12") = r->msg->path;
    int len = r->msg->path_len - 1;
    struct mm_object *o;
    register const char *p __asm__("r9");
    int n;
    int e;

    iofunc_client_info(r->ctp, r->msg->ioflag, &r->info);
    iofunc_attr_lock(dir);
    if (len == 0) {
        o = dir;
        dir = 0;
        goto done;
    }
    goto check;
denied:
    iofunc_attr_unlock(dir);
    return e;
noent:
    iofunc_attr_unlock(dir);
    return 2;
notdir:
    iofunc_attr_unlock(o);
    return 20;
check:
    e = iofunc_check_access(r->ctp, dir, 64, &r->info);
    if (e)
        goto denied;
    do { do { p = memchr(path, '/', len); } while (0); } while (0);
    if (p) {
        n = p - path;
        do { o = obj_lookup(dir, path, n); } while (0);
        if (!o)
            goto noent;
        iofunc_attr_lock(o);
        iofunc_attr_unlock(dir);
        {
        register unsigned m __asm__("r2") = o->mode;
        if ((m & 0xf000) != 0x4000)
            goto notdir;
        }
        dir = o;
        path = p;
        path++;
        len -= n + 1;
        goto check;
    }
    o = obj_lookup(dir, path, len);
    if (o)
        iofunc_attr_lock(o);
    r->namelen = len;
    r->name = path;
done:
    r->attr = o;
    r->dattr = dir;
    return 0;
}
