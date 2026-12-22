#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/dispatch.h>
#include <sys/iofunc.h>
#include <unistd.h>
#include "conn.h"
#include "mc_log.h"

typedef struct mc_session {
    unsigned char f0;
    unsigned char f1;
    char f2[2];
    int resmgr_id;
    int sh4_session;
    int st10_session;
    int name_len;
    const char *name;
} mc_session_t;

typedef struct resmgr_ctl {
    int f0;
    int pid;
    int f8;
    pthread_cond_t cond;
    pthread_mutex_t mutex;
    unsigned short flags;
    int f20;
    int f24;
    int f28;
    int f2c[2];
    conn_t *conns[4];
    int nconns;
} resmgr_ctl_t;

extern sigset_t signal_block_mask __asm__("d_080603bc");

void *resmgr_run(void) __asm__("FUN_0804f300");
int resmgr_open(resmgr_context_t *ctp, io_open_t *msg, void *handle, void *extra) __asm__("FUN_08050120");
int io_noent(resmgr_context_t *ctp, void *msg, void *handle, void *reserved) __asm__("FUN_080523e0");
int io_lseek_unsupported(void) __asm__("FUN_08051220");
mc_session_t *init_mc_session(const char *name, unsigned char f0, unsigned char f1) __asm__("FUN_08053b80");
conn_t *resmgr_connection_init(int port, void *poll, int quiet) __asm__("FUN_08053c20");
resmgr_ctl_t *resmgr_ctl_init(resmgr_ctl_t *ctl, void *poll) __asm__("FUN_08053d60");
int resmgr_thread(void) __asm__("FUN_08053e20");
int resmgr_start(pthread_t *thread, pthread_attr_t *attr) __asm__("FUN_08053e60");
void resmgr_shutdown(void) __asm__("FUN_08053ee0");
int multicons_init(conn_t *conn, multicons_t *mc) __asm__("FUN_08046ea0");
multifile_t *multifile_init(multifile_t *mf) __asm__("FUN_080477c0");

int io_lseek_unsupported(void)
{
    MC_DEBUG(3, 0x100, "\tio_lseek\n");
    return ENOSYS;
}

int io_noent(resmgr_context_t *ctp, void *msg, void *handle, void *reserved)
{
    MC_DEBUG(2, 0x100, "\tio_noent\n");
    return 0;
}

mc_session_t *init_mc_session(const char *name, unsigned char f0, unsigned char f1)
{
    mc_session_t *s;

    s = malloc(sizeof(*s));
    if (s == NULL) {
        mc_print(0, "malloc() FAILED in init_mc_session(): %s\n", strerror(errno));
        exit(-1);
    }
    memset(s, 0, sizeof(*s));
    s->f0 = f0;
    s->f1 = f1;
    s->resmgr_id = -1;
    s->sh4_session = -1;
    s->st10_session = -1;
    if (name != NULL)
        s->name_len = strlen(name);
    s->name = name;
    return s;
}

conn_t *resmgr_connection_init(int port, void *poll, int quiet)
{
    conn_t *conn;

    conn = malloc(0x108);
    MC_DEBUG(2, 1, "resmgr_connection_init(%d, 0x%08x, %d)\n", port, poll, quiet);
    if (conn == NULL) {
        mc_print(0, "malloc() FAILED in resmgr_connection_init(): %s\n", strerror(errno));
        exit(-1);
    }
    memset(conn, 0, 0x108);
    conn->file_state = 1;
    conn->desc = (conn_desc_t *)init_mc_session(NULL, 2, 0);
    conn->poll = poll;
    multicons_init(conn, malloc(sizeof(multicons_t)));
    conn->multifile = multifile_init(malloc(sizeof(multifile_t)));
    conn->port = port;
    conn->fcc[5] = 0x49;
    conn->flags = 0x20;
    conn->startup_time = 40000;
    conn->close_time = mc_time_ms();
    return conn;
}

resmgr_ctl_t *resmgr_ctl_init(resmgr_ctl_t *ctl, void *poll)
{
    int i = 0;

    if (ctl == NULL) {
        ctl = malloc(sizeof(*ctl));
        if (ctl == NULL) {
            mc_print(0, "FAILED to alloc resmgr struct ...\n");
            exit(-1);
        }
    }
    ctl->f0 = 0;
    ctl->pid = getpid();
    ctl->f8 = (int)poll;
    pthread_cond_init(&ctl->cond, NULL);
    pthread_mutex_init(&ctl->mutex, NULL);
    ctl->flags = 0x1000;
    ctl->f20 = 0;
    ctl->f28 = 0;
    for (; i < 4; i++)
        ctl->conns[i] = NULL;
    ctl->conns[0] = resmgr_connection_init(851, poll, 0);
    ctl->nconns = 1;
    return ctl;
}

int resmgr_thread(void)
{
    pthread_sigmask(SIG_SETMASK, &signal_block_mask, NULL);
    resmgr_run();
    return 0;
}

int resmgr_start(pthread_t *thread, pthread_attr_t *attr)
{
    if (pthread_attr_init(attr) == 0 && pthread_attr_setdetachstate(attr, PTHREAD_CREATE_DETACHED) == 0) {
        if (pthread_create(thread, attr, (void *(*)(void *))resmgr_thread, NULL) == 0)
            return 0;
    }
    return -1;
}

void resmgr_shutdown(void)
{
    int i = 0;

    for (; i < mc_config.nconns; i++) {
        if (mc_config.conns[i]->desc->f4 >= 0) {
            mc_print(0, "detaching from filesystem at %s\n", mc_config.conns[i]->desc->name);
            resmgr_detach((dispatch_t *)mc_config.f0[0], mc_config.conns[i]->desc->f4, 0);
        }
    }
    dispatch_destroy((dispatch_t *)mc_config.f0[0]);
}
