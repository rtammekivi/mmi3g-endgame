/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct iofunc_attr {
    void *mount;
    unsigned int flags;
};

struct resmgr_context {
    char pad0[0x48];
    int status;
};

int resmgr_msgwrite(struct resmgr_context *ctp, const void *msg, int size, int offset) __asm__("FUN_08048b0c");
int iofunc_attr_lock(struct iofunc_attr *attr) __asm__("FUN_080479fc");
int iofunc_attr_unlock(struct iofunc_attr *attr) __asm__("FUN_08047c80");

int MediaRm_ReplyData(struct iofunc_attr *attr, struct resmgr_context *ctp, const void *buf, int n) __asm__("FUN_081fec9c");

int MediaRm_ReplyData(struct iofunc_attr *attr, struct resmgr_context *ctp, const void *buf, int n)
{
    int ret = 0;
    int r;

    if (attr == 0)
        ret = 22;
    else if (ctp == 0)
        ret = 22;
    else {
        r = resmgr_msgwrite(ctp, buf, n, 0);
        if (r != n)
            ret = 89;
        else {
            ctp->status = r;
            if (iofunc_attr_lock(attr) != 0)
                ret = 89;
            else {
                attr->flags |= 2;
                if (iofunc_attr_unlock(attr) != 0)
                    ret = 89;
            }
        }
    }
    return ret;
}
