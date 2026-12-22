#include <stdlib.h>
#include "lvm.h"
#include "res_object.h"

res_object_t *res_objbase_create(res_mount_t mount, res_unmount_t unmount, res_ctl_t ctl, int size)
{
    res_object_t *obj;

    if (size < 0) {
        LVM_TRACE(LVM_LOG_ERROR, 18, "derived size < 0 (%d)\n", size);
        return NULL;
    }
    if (size < sizeof(res_object_t)) {
        LVM_TRACE(LVM_LOG_ERROR, 25, "derived type too small (needs %d, is %d!\n", sizeof(res_object_t), size);
        return NULL;
    }
    obj = calloc(size, 1);
    if (obj != NULL) {
        obj->mount = mount;
        obj->unmount = unmount;
        obj->ctl = ctl;
    }
    return obj;
}

int res_objbase_set_magic(res_object_t *obj, int magic)
{
    if (obj == NULL)
        return -1;
    obj->magic = magic;
    return 0;
}

int res_objbase_check_magic(res_object_t *obj, int magic)
{
    if (res_ptr_valid(obj) && obj->magic == magic)
        return 0;
    return -1;
}

const char *res_objbase_type_name(int type)
{
    switch (type) {
    case LVM_TPE_FILEDEF:
        return "LVM_TPE_FILEDEF";
    case LVM_TPE_FILEDB:
        return "LVM_TPE_FILEDB";
    case LVM_TPE_STORAGE:
        return "LVM_TPE_STORAGE";
    case LVM_TPE_PACKAGE:
        return "LVM_TPE_PACKAGE";
    }
    return "???";
}
