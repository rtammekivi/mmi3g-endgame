#ifndef RES_OBJECT_H
#define RES_OBJECT_H

enum res_object_type {
    LVM_TPE_FILEDEF = 1,
    LVM_TPE_FILEDB = 2,
    LVM_TPE_STORAGE = 3,
    LVM_TPE_PACKAGE = 4
};

enum res_object_ctl {
    RES_CTL_DESTROY = 1,
    RES_CTL_GET_NAME = 3,
    RES_CTL_GET_STATE = 5,
    RES_CTL_INSTALL = 8,
    RES_CTL_GET_OWNER = 9,
    RES_CTL_GET_TYPE = 10,
    RES_CTL_GET_REFCOUNT = 0x1003,
    RES_CTL_FILEDEF_RECALC = 0x1004,
    RES_CTL_ACTIVATE = 0x1005,
    RES_CTL_DEACTIVATE = 0x1006,
    RES_CTL_GET_ERROR_TEXT = 0x1008,
    RES_CTL_GET_PATH = 0x100c,
    RES_CTL_INITIALIZE = 0x1550,
    RES_CTL_DECLARE_BAD = 0x2000,
    RES_CTL_DECLARE_GOOD = 0x2001,
    RES_CTL_WRITE_ENABLE = 0x4101,
    RES_CTL_WRITE_DISABLE = 0x4102,
    RES_CTL_PACKAGE_RECALC = 0x4203,
    RES_CTL_GET_FILEDEFS = 0x4300,
    RES_CTL_GET_SET = 0x4c42,
    RES_CTL_LOCK = 0x5111,
    RES_CTL_UNLOCK = 0x5112,
    RES_CTL_THOROUGH_CHECK = 0x5291,
    RES_CTL_GET_PROJECT = 0x52a0,
    RES_CTL_GET_MARKET = 0x52a1,
    RES_CTL_GET_CUSTOMER = 0x52a2,
    RES_CTL_FREE = 0x6001,
    RES_CTL_GET_INFO = 0x7001,
    RES_CTL_SET_CALLBACKS = 0x9000,
    RES_CTL_ZAP = 0x9020,
    RES_CTL_GET_DIGEST = 0x9214,
    RES_CTL_GET_SIGNATURE = 0x9215,
    RES_CTL_QUICK_CHECK = 0x9542,
    RES_CTL_GET_DESCRIPTION = 0xf251
};

#define RES_ANY 0xffff

typedef struct res_object res_object_t;

struct res_object {
    int magic;
    int type;
    int (*mount)(res_object_t *obj, int arg);
    int (*unmount)(res_object_t *obj);
    int (*ctl)(res_object_t *obj, int cmd, void *arg);
};

#define RES_BADOBJ(p) (((p) == NULL) || ((p) == (void *)-1))

static inline int res_ptr_valid(const void *p)
{
    return p != NULL && p != (void *)-1;
}

typedef int (*res_mount_t)(res_object_t *obj, int arg);
typedef int (*res_unmount_t)(res_object_t *obj);
typedef int (*res_ctl_t)(res_object_t *obj, int cmd, void *arg);

res_object_t *res_objbase_create(res_mount_t mount, res_unmount_t unmount, res_ctl_t ctl, int size) __asm__("FUN_080482a0");
int res_objbase_set_magic(res_object_t *obj, int magic) __asm__("FUN_08048380");
int res_objbase_check_magic(res_object_t *obj, int magic) __asm__("FUN_080483a0");
const char *res_objbase_type_name(int type) __asm__("FUN_080483c0");

#endif
