#include <devctl.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/dcmd_blk.h>
#include <sys/dcmd_chr.h>
#include <sys/ioctl.h>
#include <sys/iofunc.h>
#include <sys/neutrino.h>
#include <sys/resmgr.h>
#include <sys/statvfs.h>
#include <termios.h>
#include <unistd.h>
#include "buffer_ocb.h"
#include "conn.h"
#include "logfile.h"
#include "mc_log.h"
#include "sbuff.h"

#define DCMD_ALL_GETFLAGS __DIOF(_DCMD_ALL, 1, int)
#define DCMD_ALL_SETFLAGS __DIOT(_DCMD_ALL, 2, int)
#define DCMD_MC_SCOPE __DIOT(_DCMD_MISC, 1, int)
#define DCMD_MC_LEVEL __DIOT(_DCMD_MISC, 2, int)
#define DCMD_MC_NOTIFY __DIOT(_DCMD_MISC, 3, int)
#define DCMD_MC_FALLBACK_LEVEL __DIOT(_DCMD_MISC, 4, int)
#define DCMD_MC_FLAGS __DIOT(_DCMD_MISC, 8, int)
#define DCMD_MC_LOG_START __DION(_DCMD_MISC, 16)
#define DCMD_MC_LOG_STOP __DION(_DCMD_MISC, 32)
#define DCMD_MC_LOG_PATH __DIOT(_DCMD_MISC, 64, int)
#define DCMD_MC_LOG_SIZE __DIOT(_DCMD_MISC, 128, int)

typedef union control {
    char byte;
    short word;
    int value;
} control_t;

typedef struct notify_request {
    int pid;
    int tid;
    int flags;
    int signal;
} notify_request_t;

extern char devctl_data[0x200] __asm__("d_0805fe20") __attribute__((aligned(4)));
extern iov_t devctl_iov __asm__("d_08060020");
extern struct termios tty_termios __asm__("d_08060370");
extern struct winsize tty_winsize __asm__("d_080603d4");
extern struct _ttyinfo tty_info __asm__("d_080606cc");
extern char *log_wanted __asm__("d_08060030");
extern int log_size __asm__("d_08060034");

void tty_print_termios(struct termios *t) __asm__("FUN_080589a0");
int announce_set_path(conn_t *conn, struct _ttyinfo *info, const char *path) __asm__("FUN_08058ba0");
int log_thread_start(void) __asm__("FUN_08042c80");
void multicons_set_state(multicons_t *mc, unsigned int level) __asm__("FUN_08047fc0");
void multicons_set_level(conn_t *conn) __asm__("FUN_08047360");
int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, buffer_ocb_t *ocb) __asm__("FUN_08051280");

#define REPLY() \
    do { \
        SETIOV(&devctl_iov, devctl_data, msg->i.nbytes); \
        MsgWritev(ctp->rcvid, &devctl_iov, 1, sizeof(msg->o)); \
    } while (0)

#define FETCH() \
    do { \
        SETIOV(&devctl_iov, devctl_data, msg->i.nbytes); \
        MsgReadv(ctp->rcvid, &devctl_iov, 1, sizeof(msg->i)); \
    } while (0)

int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, buffer_ocb_t *ocb)
{
    conn_t *conn = ocb->attr->conn;
    unsigned int n = 0;
    int ret;
    unsigned int i;
    mc_config_t *cfg;
    unsigned int count;
    unsigned int j;
    buffer_t *buf;
    struct statvfs *st;
    notify_request_t *notify;
    control_t *data;

    MC_DEBUG(3, 0x800,
             "  io_devctl\t\"%s\", pid %d\n\t\ttype\t%d\n\t\tcomb_len\t%d\n\t\tdcommand\t0x%08x\n\t\tnbytes\t%ld\n"
             "\t\tzero\t%ld\n",
             ocb->attr->name, ctp->info.pid, msg->i.type, msg->i.combine_len, msg->i.dcmd, msg->i.nbytes, msg->i.zero);
    if (msg->i.combine_len & _IO_COMBINE_FLAG)
        MC_DEBUG(2, 0x800, "combined msg\n");
    if (ocb->attr->attr.inode == conn->fc0) {
        if (msg->i.nbytes <= 0) {
            mc_print(0, "io_devctl: no length\n");
            return EINVAL;
        }
        switch (msg->i.dcmd) {
        case DCMD_MC_SCOPE:
            data = _DEVCTL_DATA(msg->i);
            MC_DEBUG(0, 0x800, "devctrl g_dbg_scope: %08x, l = %d\n", data->value, msg->i.nbytes);
            mc_scope = data->byte;
            return EOK;
        case DCMD_MC_LEVEL:
            data = _DEVCTL_DATA(msg->i);
            MC_DEBUG(0, 0x800, "devctrl set_dbglvl: %08x, l = %d\n", data->value, msg->i.nbytes);
            conn->desc->init_level = data->value & 3;
            multicons_set_state(conn->multicons, conn->desc->init_level);
            multicons_set_level(conn);
            return EOK;
        case DCMD_MC_FALLBACK_LEVEL:
            data = _DEVCTL_DATA(msg->i);
            MC_DEBUG(0, 0x800, "devctrl set_dbglvl_fallback: %08x, l = %d\n", data->value, msg->i.nbytes);
            conn->desc->level = data->value & 3;
            return EOK;
        case DCMD_MC_FLAGS:
            data = _DEVCTL_DATA(msg->i);
            MC_DEBUG(0, 0x800, "devctrl g_dbg_scope: %08x, l = %d\n", data->value, msg->i.nbytes);
            mc_config.flags = data->value;
            if (data->value & 0x20) {
                conn->flags |= 0x20;
                multicons_set_state(conn->multicons, conn->desc->init_level);
                multicons_set_level(conn);
                conn->close_time = mc_time_ms();
            }
            return EOK;
        case DCMD_MC_NOTIFY:
            notify = _DEVCTL_DATA(msg->i);
            MC_DEBUG(0, 0x800, "devctrl SET_NOTIFY: pid %d, tid %d, flags %08x\n", notify->pid, notify->tid,
                     notify->flags);
            if (ocb->pid != notify->pid) {
                MC_DEBUG(0, 0x800, "devctrl SET_NOTIFY: pid differs from caller!\n");
                return EINVAL;
            }
            ocb->tid = notify->tid;
            ocb->notify_flags = notify->flags;
            ocb->notify_signal = notify->signal;
            break;
        case DCMD_MC_LOG_PATH:
            if (log_wanted != NULL)
                free(log_wanted);
            log_wanted = strdup(_DEVCTL_DATA(msg->i));
            mc_print(0, "new path %s\n", log_wanted);
            break;
        case DCMD_MC_LOG_SIZE:
            log_size = *(int *)_DEVCTL_DATA(msg->i);
            mc_print(0, "new size %d\n", log_size);
            break;
        case DCMD_MC_LOG_START:
            n = 0;
            if (log_thread_start() == 0) {
                for (i = 0; i < mc_config.nconns; i = n) {
                    mc_config.conns[i]->file_state |= 2;
                    n = i + 1;
                }
                if (mc_config.flags & 0x4000)
                    mc_config.flags ^= 0x4000;
            }
            break;
        case DCMD_MC_LOG_STOP:
            n = 0;
            cfg = &mc_config;
            count = cfg->nconns;
            j = 0;
        next:
            if (count <= n)
                goto done;
            if (cfg->conns[j]->file_state & 2)
                cfg->conns[j]->file_state ^= 2;
            cfg = &mc_config;
            n++;
            j = n;
            goto next;
        done:
            break;
        default:
            return ENOSYS;
        }
        if (conn->flags & 0x100) {
            delay(1);
            return EOK;
        }
        ret = iofunc_devctl_default(ctp, msg, (iofunc_ocb_t *)ocb);
        if (ret != _RESMGR_DEFAULT)
            return ret;
        return ENOSYS;
    }
    switch (msg->i.dcmd) {
    case TIOCGWINSZ:
        MC_DEBUG(2, 0x800, "TIOCGWINSZ \"%s\"\n", ocb->attr->name);
        if (msg->i.nbytes != sizeof(struct winsize)) {
            MC_DEBUG(0, 0x800, "wrong size of data (was %d, should be %d)\n", msg->i.nbytes, sizeof(struct winsize));
            return EINVAL;
        }
        memcpy(devctl_data, &tty_winsize, sizeof(tty_winsize));
        REPLY();
        break;
    case DCMD_FSYS_STATVFS:
        MC_DEBUG(2, 0x800, "DCMD_FSYS_STATVFS\n");
        memset(devctl_data, 0, sizeof(*st));
        st = (struct statvfs *)devctl_data;
        strcpy(st->f_basetype, "multicore");
        st->f_bsize = 1024;
        st->f_frsize = 1460;
        st->f_blocks = ((sbuff_list_t *)conn->buffers->out)->f18;
        buf = conn->buffers->sock;
        n = 0;
        while (buf->used != 0) {
            buf = buf->next;
            if (++n >= st->f_blocks)
                break;
        }
        st->f_bfree = st->f_blocks - n;
        st->f_bavail = st->f_blocks - n;
        REPLY();
        break;
    case DCMD_CHR_TCSETSID:
        MC_DEBUG(2, 0x800, "DCMD_CHR_TCSETSID \"%s\"\n", ocb->attr->name);
        break;
    case DCMD_FSYS_MOUNTED_ON:
        MC_DEBUG(2, 0x800, "DCMD_FSYS_MOUNTED_ON\n");
        strcpy(devctl_data, "multicored");
        REPLY();
        break;
    case DCMD_FSYS_MOUNTED_BY:
        MC_DEBUG(2, 0x800, "DCMD_FSYS_MOUNTED_BY\n");
        memcpy(devctl_data, conn->desc->name, strlen(conn->desc->name));
        REPLY();
        break;
    case DCMD_CHR_TTYINFO:
        MC_DEBUG(2, 0x800, "DCMD_CHR_TTYINFO \"%s\"\n", ocb->attr->name);
        if (msg->i.nbytes != sizeof(struct _ttyinfo)) {
            MC_DEBUG(0, 0x800, "wrong size of data (was %d, should be %d)\n", msg->i.nbytes, sizeof(struct _ttyinfo));
            return EINVAL;
        }
        announce_set_path(conn, &tty_info, ocb->attr->name);
        memcpy(devctl_data, &tty_info, sizeof(tty_info));
        REPLY();
        break;
    case TIOCGPGRP:
        if (msg->i.nbytes != sizeof(int)) {
            mc_print(0, "io_devctl:TIOCGPGRP wrong size\n");
            return EINVAL;
        }
        n = getpgrp();
        *(int *)devctl_data = n;
        REPLY();
        MC_DEBUG(2, 0x800, "TIOCGPGRP \"%s\": %d\n", ocb->attr->name, n);
        break;
    case DCMD_CHR_TCDRAIN:
        MC_DEBUG(2, 0x800, "DCMD_CHR_TCDRAIN \"%s\"\n", ocb->attr->name);
        break;
    case DCMD_CHR_ISATTY:
        MC_DEBUG(2, 0x800, "DCMD_CHR_ISATTY \"%s\"\n", ocb->attr->name);
        break;
    case DCMD_CHR_TCSETATTRD:
        MC_DEBUG(2, 0x800, "DCMD_CHR_TCSETATTRD \"%s\"\n", ocb->attr->name);
        break;
    case DCMD_CHR_TCFLOW:
        MC_DEBUG(2, 0x800, "DCMD_CHR_TCFLOW \"%s\"\n", ocb->attr->name);
        break;
    case DCMD_ALL_GETFLAGS:
        if (msg->i.nbytes != sizeof(int)) {
            mc_print(0, "io_devctl:GETFLAGS wrong size\n");
            return EINVAL;
        }
        if (ocb->ioflag & O_NONBLOCK)
            n = O_NONBLOCK;
        *(int *)devctl_data = n;
        REPLY();
        MC_DEBUG(2, 0x800, "DCMD_ALL_GETFLAGS \"%s\": %d\n", ocb->attr->name, n);
        break;
    case TIOCSTI:
        MC_DEBUG(2, 0x800, "TIOCSTI \"%s\"\n", ocb->attr->name);
        break;
    case DCMD_CHR_TCFLUSH:
        MC_DEBUG(2, 0x800, "DCMD_CHR_TCFLUSH \"%s\"\n", ocb->attr->name);
        break;
    case DCMD_CHR_TCGETSID:
        MC_DEBUG(2, 0x800, "DCMD_CHR_TCGETSID \"%s\"\n", ocb->attr->name);
        break;
    case DCMD_CHR_TCSETATTRF:
        MC_DEBUG(2, 0x800, "DCMD_CHR_TCSETATTRF \"%s\"\n", ocb->attr->name);
        break;
    case DCMD_CHR_TCGETATTR:
        MC_DEBUG(2, 0x800, "DCMD_CHR_TCGETATTR \"%s\"\n", ocb->attr->name);
        if (msg->i.nbytes != sizeof(struct termios)) {
            MC_DEBUG(0, 0x800, "wrong size of data (was %d, should be %d)\n", msg->i.nbytes, sizeof(struct termios));
            return EINVAL;
        }
        *(struct termios *)devctl_data = tty_termios;
        REPLY();
        break;
    case DCMD_CHR_TCSETPGRP:
        if (msg->i.nbytes != sizeof(int)) {
            mc_print(0, "io_devctl: DCMD_CHR_TCSETPGRP wrong size\n");
            return EINVAL;
        }
        FETCH();
        MC_DEBUG(2, 0x800, "DCMD_CHR_TCSETPGRP \"%s\": %d\n", ocb->attr->name, devctl_data[0]);
        break;
    case DCMD_CHR_TCSETATTR:
        MC_DEBUG(2, 0x800, "DCMD_CHR_TCSETATTR \"%s\"\n", ocb->attr->name);
        if (msg->i.nbytes != sizeof(struct termios)) {
            MC_DEBUG(0, 0x800, "wrong size of data (was %d, should be %d)\n", msg->i.nbytes, sizeof(struct termios));
            return EINVAL;
        }
        FETCH();
        tty_print_termios((struct termios *)devctl_data);
        break;
    case DCMD_ALL_SETFLAGS:
        if (msg->i.nbytes == sizeof(int)) {
            FETCH();
            n = *(int *)devctl_data;
            if (n & O_NONBLOCK)
                ocb->ioflag |= O_NONBLOCK;
            else if (ocb->ioflag & O_NONBLOCK)
                ocb->ioflag ^= O_NONBLOCK;
            MC_DEBUG(2, 0x800, "DCMD_ALL_SETFLAGS \"%s\": %d\n", ocb->attr->name, n);
        } else {
            mc_print(0, "io_devctl:SETFLAGS wrong size\n");
            return EINVAL;
        }
        break;
    case DCMD_FSYS_MOUNTED_AT:
        MC_DEBUG(2, 0x800, "DCMD_FSYS_MOUNTED_AT\n");
        break;
    case TCSBRK:
        MC_DEBUG(2, 0x800, "TCSBRK \"%s\"\n", ocb->attr->name);
        break;
    default:
        MC_DEBUG(2, 0x800, "unknown devctl(), %08x\n", msg->i.dcmd);
        break;
    }
    return EOK;
}
