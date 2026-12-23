#include <stdlib.h>
#include <string.h>
#include "io_resmgr.h"

int io_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
    struct stat st;
    lvm_attr_t *attr;
    io_obj_t *obj;
    int ret = ENOENT;

    LVM_TRACE(2, 26, "open path: [%s], allocate (%d)\n", msg->connect.path, sizeof(*attr));
    obj = io_dir_open_file(io_root, msg->connect.path, 0);
    if (obj != NULL) {
        attr = calloc(sizeof(*attr), 1);
        attr->obj = obj;
        if (attr != NULL) {
            IOFUNC_NOTIFY_INIT(attr->notify);
            if (obj->stat(obj, &st) == 0) {
                off64_t size;

                attr->attr.mode = st.st_mode;
                size = st.st_size;
                attr->attr.mtime = st.st_mtime;
                attr->attr.atime = st.st_atime;
                attr->attr.ctime = st.st_ctime;
                attr->attr.inode = st.st_ino;
                attr->attr.nbytes = size;
                strcpy(attr->path, msg->connect.path);
                ret = iofunc_open_default(ctp, msg, &attr->attr, extra);
            }
        }
        if (attr == NULL) {
            io_dir_close_file(obj);
            ret = ENOMEM;
        } else if (ret == EOK) {
            *(lvm_attr_t **)_resmgr_ocb(ctp, &ctp->info) = attr;
        }
    }
    LVM_TRACE(2, 70, "returns with %d, errno %d\n", ret, errno);
    return ret;
}
