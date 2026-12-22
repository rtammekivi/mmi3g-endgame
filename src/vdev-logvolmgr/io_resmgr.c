#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "io_resmgr.h"

extern resmgr_connect_funcs_t io_connect_funcs __asm__("d_0806e7b8");
extern resmgr_io_funcs_t io_io_funcs __asm__("d_0806e7dc");
extern iofunc_attr_t io_attr __asm__("d_0806e848");

int pathmgr_symlink(const char *path, const char *symlink);
int pathmgr_unlink(const char *path);

int io_resmgr_cleanup(void) __asm__("FUN_08044760");
int io_resmgr_start(const char *path) __asm__("FUN_08044800");
int lvm_iobase_init(void) __asm__("FUN_08044b00");
int io_hello_dev_add(const char *path) __asm__("FUN_08044100");
int io_acdb_dev_add(const char *path) __asm__("FUN_080553e0");
int io_comm_dev_add(const char *path) __asm__("FUN_08055ba0");

int io_resmgr_cleanup(void)
{
    LVM_TRACE(5, 49, "detaching from /dev..\n");
    pathmgr_unlink("/dev/lvm");
    pathmgr_unlink("/dev/lvm/acios_db.ini");
    return 0;
}

int io_resmgr_start(const char *path)
{
    dispatch_t *dpp;
    resmgr_attr_t rattr;
    thread_pool_attr_t pattr;
    thread_pool_t *pool;

    dpp = dispatch_create();
    if (dpp == NULL) {
        printf("dispatch create failed\n");
        return 1;
    }
    memset(&rattr, 0, sizeof(rattr));
    rattr.nparts_max = 1;
    rattr.msg_max_size = 0x800;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &io_connect_funcs, _RESMGR_IO_NFUNCS, &io_io_funcs);
    io_io_funcs.read = io_read;
    io_io_funcs.stat = io_stat;
    io_io_funcs.notify = io_notify;
    io_io_funcs.write = io_writed;
    io_connect_funcs.open = io_open;
    io_io_funcs.close_ocb = io_close;
    iofunc_attr_init(&io_attr, S_IFDIR | 0777, NULL, NULL);
    if (resmgr_attach(dpp, &rattr, path, _FTYPE_ANY, _RESMGR_FLAG_DIR | _RESMGR_FLAG_SELF, &io_connect_funcs,
                      &io_io_funcs, (void *)&io_attr) == -1) {
        printf("attach failed\n");
        return 1;
    }
    io_root = io_dir_create_root();
    if (io_root != NULL) {
        io_hello_dev_add("comif/hi");
        io_acdb_dev_add("acios_db.ini");
        io_comm_dev_add("comif/console");
        pathmgr_unlink("/dev/lvm/acios_db.ini");
        pathmgr_unlink("/dev/lvm");
        pathmgr_symlink("/mnt/lvm/comif/console", "/dev/lvm");
        pathmgr_symlink("/mnt/lvm/acios_db.ini", "/dev/lvm/acios_db.ini");
        LVM_TRACE(5, 112, "devices assigned\n");
        memset(&pattr, 0, sizeof(pattr));
        pattr.handle = dpp;
        pattr.context_alloc = dispatch_context_alloc;
        pattr.block_func = dispatch_block;
        pattr.unblock_func = dispatch_unblock;
        pattr.handler_func = dispatch_handler;
        pattr.context_free = dispatch_context_free;
        pattr.lo_water = 3;
        pattr.hi_water = 4;
        pattr.increment = 1;
        pattr.maximum = 5;
        pool = thread_pool_create(&pattr, POOL_FLAG_EXIT_SELF);
        if (pool == NULL) {
            LVM_TRACE(5, 130, "Unable to initialize thread pool.\n");
            return 1;
        }
        thread_pool_start(pool);
        for (;;)
            sleep(10);
    } else {
        LVM_TRACE(5, 139, "could not create root dir!\n");
        return -1;
    }
}

int lvm_iobase_init(void)
{
    LVM_TRACE(5, 23, "starting resource manager..\n");
    return io_resmgr_start("/mnt/lvm");
}
