#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/dispatch.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <unistd.h>
#include "buffer_ocb.h"
#include "conn.h"
#include "file_attr.h"
#include "mc_log.h"

extern int log_streams __asm__("d_08060678");
extern resmgr_connect_funcs_t connect_funcs __asm__("d_080605d4");
extern resmgr_io_funcs_t io_funcs __asm__("d_08060568");
extern iofunc_funcs_t ocb_funcs __asm__("d_0805fb28");

int io_open(resmgr_context_t *ctp, io_open_t *msg, file_attr_t *handle, void *extra) __asm__("FUN_08050120");
int io_noent(resmgr_context_t *ctp, void *msg, void *handle, void *reserved) __asm__("FUN_080523e0");
int io_stat(resmgr_context_t *ctp, io_stat_t *msg, buffer_ocb_t *ocb) __asm__("FUN_08052900");
int io_read(resmgr_context_t *ctp, io_read_t *msg, buffer_ocb_t *ocb) __asm__("FUN_08052c00");
int io_write(resmgr_context_t *ctp, io_write_t *msg, buffer_ocb_t *ocb) __asm__("FUN_08050720");
int io_lseek_unsupported(void) __asm__("FUN_08051220");
int io_unblock(resmgr_context_t *ctp, io_pulse_t *msg, buffer_ocb_t *ocb) __asm__("FUN_08053860");
int io_close_ocb(resmgr_context_t *ctp, void *reserved, buffer_ocb_t *ocb) __asm__("FUN_08053a20");
int io_notify(resmgr_context_t *ctp, io_notify_t *msg, buffer_ocb_t *ocb) __asm__("FUN_08052640");
int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, buffer_ocb_t *ocb) __asm__("FUN_08051280");
int line_buffer_init(void) __asm__("FUN_08045640");
int source_set_thread(pthread_t thread, int source, int limit) __asm__("FUN_080464c0");
int resmgr_run(void) __asm__("FUN_0804f300");

int resmgr_run(void)
{
    dispatch_t *dpp;
    resmgr_attr_t rattr;
    dispatch_context_t *ctp;
    dispatch_context_t *new;
    iofunc_mount_t *mount;
    file_conn_t *conn;
    int i = 0;
    int id;
    int fd;

    log_streams = 0;
    for (; i < mc_config.nconns; i++) {
        conn = (file_conn_t *)mc_config.conns[i];
        fd = open(((conn_t *)conn)->desc->name, O_RDONLY);
        if (fd != -1) {
            close(fd);
            mc_print(0, "Path \"%s\" already exist, exit..\n", ((conn_t *)conn)->desc->name);
            return 1;
        }
    }
    dpp = dispatch_create();
    if (dpp == NULL) {
        mc_print(0, "Unable to allocate dispatch handle.\n");
        return 1;
    }
    line_buffer_init();
    memset(&rattr, 0, sizeof(rattr));
    rattr.nparts_max = 2;
    rattr.msg_max_size = 0x800;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs, _RESMGR_IO_NFUNCS, &io_funcs);
    connect_funcs.open = (void *)io_open;
    connect_funcs.unlink = (void *)io_noent;
    io_funcs.stat = (void *)io_stat;
    io_funcs.read = (void *)io_read;
    io_funcs.write = (void *)io_write;
    io_funcs.lseek = (void *)io_lseek_unsupported;
    io_funcs.unblock = (void *)io_unblock;
    io_funcs.close_ocb = (void *)io_close_ocb;
    io_funcs.notify = (void *)io_notify;
    io_funcs.devctl = (void *)io_devctl;
    for (i = 0; i < mc_config.nconns; i++) {
        conn = (file_conn_t *)mc_config.conns[i];
        mount = malloc(sizeof(*mount));
        mount->flags = 0;
        mount->conf = 0;
        mount->dev = 0;
        mount->blocksize = 0x400;
        mount->funcs = &ocb_funcs;
        source_set_thread(pthread_self(), 0, 0x4000);
        iofunc_attr_init((iofunc_attr_t *)&conn->f0[10], 0x51b6, NULL, NULL);
        ((iofunc_attr_t *)&conn->f0[10])->mount = mount;
        conn->f0[38] = (int)conn;
        resmgr_lists_init(conn);
        conn->root->conn = (conn_t *)conn;
        conn->root->attr.mount = mount;
        id = resmgr_attach(dpp, &rattr, ((conn_t *)conn)->desc->name, _FTYPE_ANY, 0x300, &connect_funcs, &io_funcs,
                           (void *)&conn->f0[10]);
        if (id == -1) {
            mc_print(0, "Unable to attach at %s.\n", ((conn_t *)conn)->desc->name);
            return 1;
        }
        mc_config.conns[i]->desc->f4 = id;
        mc_print(0, "attached to filesystem at %s, port %d\n", ((conn_t *)conn)->desc->name, ((conn_t *)conn)->port);
        ((conn_t *)conn)->f100 = 1;
        ((conn_t *)conn)->f101 = 1;
    }
    ctp = dispatch_context_alloc(dpp);
    mc_config.f0[0] = (int)dpp;
    while (!mc_exiting) {
        new = dispatch_block(ctp);
        if (new == NULL) {
            if (errno != EINTR) {
                mc_print(0, "NULL context pointer in dispatch_block\n");
                return 1;
            }
        } else {
            if (new != ctp) {
                mc_print(0, "dispatch_context reallocated\n");
                ctp = new;
            }
            dispatch_handler(ctp);
        }
    }
    return 0;
}
