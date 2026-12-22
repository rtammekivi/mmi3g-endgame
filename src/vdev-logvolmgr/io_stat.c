#include <string.h>
#include "io_resmgr.h"

int io_stat(resmgr_context_t *ctp, io_stat_t *msg, RESMGR_OCB_T *ocb)
{
    lvm_attr_t *attr;
    io_obj_t *obj;
    struct stat st;
    int ret = -1;

    memset(&st, 0, sizeof(st));
    attr = ocb->attr;
    if (msg == NULL)
        return EINVAL;
    obj = attr->obj;
    LVM_TRACE(2, 28, "on [%s]\n", attr->path);
    if (obj == NULL) {
        errno = ENOSYS;
    } else {
        ret = obj->stat(obj, &st);
        if (ret == 0)
            LVM_TRACE(2, 41, "stat inode: %x, size: %d\n", st.st_ino, st.st_size);
    }
    if (ret != 0 && ret != -1)
        return ret;
    if (ret != 0)
        return errno;
    if (st.st_blocksize == 0)
        st.st_blocksize = 1;
    if (st.st_nblocks == 0)
        st.st_nblocks = st.st_size;
    if (st.st_blocks == 0)
        st.st_blocks = st.st_size / 512;
    if (st.st_dev == 0)
        st.st_dev = 0x73232323;
    memcpy(&msg->o, &st, sizeof(st));
    SETIOV(ctp->iov, &msg->o, sizeof(msg->o));
    return _RESMGR_NPARTS(1);
}
