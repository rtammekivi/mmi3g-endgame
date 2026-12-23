/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN15CGIrcRingBufferI9E08043d44E3addEPKS0_=0x08044330 _ZN8CGIrcLogI9E08043d44E3addERKS0_=0x080443d8 _ZN9E08043d44aSERKS_=0x0806251c _ZN9E08043d44C1Ev=0x08043d44 _ZN9E08043d44D1Ev=0x08043d5c _ZN8CGIrcJobC1Ev=0x08065d3c _ZN9CHBStringC1EPKc=0x08068150 _ZN9CHBStringD1Ev=0x08067e04 */
struct Ocb;
#define IOFUNC_OCB_T struct Ocb
#define RESMGR_OCB_T struct Ocb
#define RESMGR_HANDLE_T struct _iofunc_attr

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/dispatch.h>
#include <sys/iofunc.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

extern const char ircSourceFile[] __asm__("s_0806ed64");

#include "GIrcLogEntries.h"
#include "GIrcLogEntryFields.h"
#include "irc.h"

static inline int min(int a, int b)
{
    return a < b ? a : b;
}

static inline int bufferValid(const void *buffer, int size)
{
    return buffer != 0 || size == 0;
}

static inline int argumentMissing(const void *ctp, const void *msg, const void *ocb)
{
    return ctp == 0 || msg == 0 || ocb == 0;
}

struct Pending {
    int waiting;
    int rcvid;
    int size;
};

struct Ocb {
    iofunc_ocb_t base;
    CGIrcClient client;
    CGIrcJob *job;
    int unused;
    Pending pending;
};

extern unsigned int runMode __asm__("d_08074bac");
extern int logFiles __asm__("d_08074be0");
extern int memoryLogSeconds __asm__("d_08074ba8");
extern int autoStoreSeconds __asm__("d_08074ba4");
extern int autoStoreOnShutdown __asm__("d_08074ba0");
extern int writeCacheSize __asm__("d_08074c00");
extern iofunc_mount_t ircMount __asm__("d_08074bb0");
extern iofunc_attr_t deviceAttr __asm__("d_08075668");
extern iofunc_attr_t fileAttr __asm__("d_08075610");
extern iofunc_attr_t directoryAttr __asm__("d_080755b8");
extern resmgr_connect_funcs_t connectFuncs __asm__("d_0807572c");
extern resmgr_io_funcs_t ioFuncs __asm__("d_080756c0");

int ioDevctl(resmgr_context_t *ctp, io_devctl_t *msg, Ocb *ocb) __asm__("FUN_08043b84");

Ocb *ocbCalloc(resmgr_context_t *ctp, iofunc_attr_t *attr) __asm__("FUN_08043044");
Ocb *ocbCalloc(resmgr_context_t *ctp, iofunc_attr_t *attr)
{
    Ocb *ocb = (Ocb *)calloc(1, sizeof(Ocb));
    if (ocb) {
        ocb->client.m_readSize = 4096;
        ocb->client.m_readBuffer = (char *)calloc(1, ocb->client.m_readSize);
        ocb->client.m_commandSize = 1024;
        ocb->client.m_commandBuffer = (char *)calloc(1, ocb->client.m_commandSize);
        ocb->pending.waiting = 0;
        if (ircTraceLevel > 9)
            ircTrace("ocb_calloc: %p, readBuffer %p, cmdBuffer %p\n", ocb, ocb->client.m_readBuffer,
                     ocb->client.m_commandBuffer);
        if (ircTraceLevel > 9)
            ircTrace("ocb_calloc: %p (ircObj %p), readBuffer %p, cmdBuffer %p\n", ocb, &ocb->client,
                     ocb->client.m_readBuffer, ocb->client.m_commandBuffer);
    } else if (ircTraceLevel > 0)
        ircTrace("ocb_calloc: failed to allocate %d bytes!\n", sizeof(Ocb));
    return ocb;
}

void ocbFree(Ocb *ocb) __asm__("FUN_080430f0");
void ocbFree(Ocb *ocb)
{
    if (ocb) {
        if (ircTraceLevel > 9)
            ircTrace("ocb_free: %p\n", ocb);
        if (ocb->job) {
            delete ocb->job;
            ocb->job = 0;
        }
        if (ocb->client.m_commandBuffer) {
            free(ocb->client.m_commandBuffer);
            ocb->client.m_commandBuffer = 0;
        }
        if (ocb->client.m_readBuffer) {
            free(ocb->client.m_readBuffer);
            ocb->client.m_readBuffer = 0;
        }
        free(ocb);
    }
}

int clearBuffer(int, void *buffer, int size) __asm__("FUN_0804316c");
int clearBuffer(int, void *buffer, int size)
{
    if (bufferValid(buffer, size) && buffer)
        memset(buffer, 0, size);
    return -1;
}

int openHandler(resmgr_context_t *ctp, io_open_t *msg, iofunc_attr_t *attr, void *extra) __asm__("FUN_0804319c");
int openHandler(resmgr_context_t *ctp, io_open_t *msg, iofunc_attr_t *attr, void *extra)
{
    if (ircTraceLevel > 3)
        ircTrace("open: [PID=%d TID=%d]\n", ctp->info.pid, ctp->info.tid);
    if (ircTraceLevel > 9) {
        ircTrace("open: dumping connect message:\n");
        printf("\ttype      = %d\n", msg->connect.type);
        printf("\tsubtype   = %d\n", msg->connect.subtype);
        printf("\tfile_type = %d\n", msg->connect.file_type);
        printf("\treply_max = %d\n", msg->connect.reply_max);
        printf("\tentry_max = %d\n", msg->connect.entry_max);
        printf("\tkey       = %d\n", msg->connect.key);
        printf("\thandle    = %d\n", msg->connect.handle);
        printf("\tioflag    = %d\n", msg->connect.ioflag);
        printf("\tmode      = %d\n", msg->connect.mode);
        printf("\tsflag     = %d\n", msg->connect.sflag);
        printf("\taccess    = %d\n", msg->connect.access);
        printf("\tzero      = %d\n", msg->connect.zero);
        printf("\tpath_len  = %d\n", msg->connect.path_len);
        printf("\teflag     = %d\n", msg->connect.eflag);
        printf("\textra_type= %d\n", msg->connect.extra_type);
        printf("\textra_len = %d\n", msg->connect.extra_len);
        printf("\tpath      = >%s<\n", msg->connect.path);
        printf("\textra     = >%s<\n", msg->connect.path + msg->connect.path_len + 1);
    }
    while (0) {
    }
    if (logFiles && msg->connect.path_len > 1) {
        if (strnicmp("logs", msg->connect.path, 4) == 0) {
            if (msg->connect.path_len == 5) {
                directoryAttr.inode = 0xf0fff;
                if (ircTraceLevel > 9)
                    ircTrace("open: '%s' matches special log subdir.\n", msg->connect.path);
                return iofunc_open_default(ctp, msg, &directoryAttr, extra);
            }
            CGIrcLogBase *log = ircLogByFileName(CHBString(msg->connect.path + 5));
            if (log) {
                fileAttr.inode = log->type() | 0xf0000;
                if (ircTraceLevel > 9)
                    ircTrace("open: '%s' matches inode %d.\n", msg->connect.path, fileAttr.inode);
                return iofunc_open_default(ctp, msg, &fileAttr, extra);
            }
        }
        if (ircTraceLevel > 9)
            ircTrace("open: no match for dir '%s'\n", msg->connect.path);
        return ENOENT;
    }
    int status = iofunc_open_default(ctp, msg, attr, extra);
    if (ircTraceLevel > 3)
        ircTrace("open: open_default returns %d\n", status);
    return status;
}

int writeHandler(resmgr_context_t *ctp, io_write_t *msg, Ocb *ocb) __asm__("FUN_08043414");
int writeHandler(resmgr_context_t *ctp, io_write_t *msg, Ocb *ocb)
{
    if (ircTraceLevel > 9)
        ircTrace("write: %p\n", ocb);
    int status = iofunc_write_verify(ctp, msg, &ocb->base, 0);
    if (status)
        return status;
    if (msg->i.xtype & _IO_XTYPE_MASK)
        return ENOSYS;
    if (!ocb->client.m_commandBuffer) {
        if (ircTraceLevel > 0)
            ircError("write: failed. No Buffer.\n");
        return ENOMEM;
    }
    unsigned int size = msg->i.nbytes;
    if (size > ocb->client.m_commandSize - ocb->client.m_commandOffset) {
        if (ircTraceLevel > 0)
            ircError("write: block too large for command buffer %d\n", size);
        return E2BIG;
    }
    if (ircTraceLevel > 9)
        ircTrace("write: read msg to 0x%X offset %d,%d bytes\n", ocb->client.m_commandBuffer,
                 ocb->client.m_commandOffset, size);
    if (resmgr_msgread(ctp, ocb->client.m_commandBuffer + ocb->client.m_commandOffset, size, sizeof(msg->i)) == -1) {
        if (ircTraceLevel > 0)
            ircError("write: Could not read data from client, %s\n", strerror(errno));
        return EIO;
    }
    ocb->client.m_commandOffset += size;
    ircJob = 0;
    if (ocb->job)
        ircJob = ocb->job;
    else
        ircJob = new CGIrcJob;
    if (ircJob) {
        ocb->job = ircJob;
        CGIrcJob *none = 0;
        ircJob->execute(&ocb->client);
        if (ircJob->idle()) {
            if (ircTraceLevel > 9)
                ircTrace("write: destroy job %p\n", ircJob);
            ocb->job = none;
            delete ircJob;
            ircJob = none;
        }
    } else
        return ENOMEM;
    _IO_SET_WRITE_NBYTES(ctp, size);
    if (size > 0)
        ocb->base.attr->flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
    return EOK;
}

int statHandler(resmgr_context_t *ctp, io_stat_t *msg, Ocb *ocb) __asm__("FUN_080435b4");
int statHandler(resmgr_context_t *ctp, io_stat_t *msg, Ocb *ocb)
{
    int status = iofunc_stat_default(ctp, msg, &ocb->base);
    if (ircTraceLevel > 9)
        ircTrace("irc_stat returns %d\n", status);
    return status;
}

int readDirectory(resmgr_context_t *ctp, io_read_t *msg, Ocb *ocb) __asm__("FUN_080435f0");
int readDirectory(resmgr_context_t *ctp, io_read_t *msg, Ocb *ocb)
{
    if (ircTraceLevel > 9)
        ircTrace("read: directory requested. Offset %d\n", ocb->base.offset);
    int entries = 0;
    int size = 0;
    while (ocb->base.offset < ircLogCount()) {
        CGIrcLogBase *log = ircLogAt(ocb->base.offset);
        if (!log || !ocb->client.m_readBuffer)
            break;
        struct dirent *entry = (struct dirent *)(ocb->client.m_readBuffer + size);
        int length = log->name().length();
        int recordLength = (sizeof(struct dirent) + length + 3) & ~3;
        if (size + recordLength > msg->i.nbytes)
            break;
        entry->d_ino = log->type() | 0xf0000;
        entry->d_offset = ocb->base.offset;
        entry->d_reclen = recordLength;
        entry->d_namelen = length;
        memcpy(entry->d_name, log->name().c_str(), length);
        ocb->base.offset++;
        size += recordLength;
        if (ircTraceLevel > 9)
            ircTrace("read: file %s, ino %d, reclen %d\n", entry->d_name, entry->d_ino, entry->d_reclen);
        entries++;
    }
    if (ircTraceLevel > 3)
        ircTrace("read: %d dir entries. Message size %d Bytes.\n", entries, size);
    ocb->client.m_readOffset = 0;
    ocb->client.m_available = 0;
    SETIOV(ctp->iov, ocb->client.m_readBuffer, size);
    _IO_SET_READ_NBYTES(ctp, size);
    return _RESMGR_NPARTS(1);
}

int readLogFile(resmgr_context_t *ctp, io_read_t *msg, Ocb *ocb) __asm__("FUN_08043744");
int readLogFile(resmgr_context_t *ctp, io_read_t *msg, Ocb *ocb)
{
    unsigned short id = ocb->base.attr->inode;
    if (ircTraceLevel > 9)
        ircTrace("read: file with inode %i requested\n", ocb->base.attr->inode);
    if (id == 0xfff)
        return readDirectory(ctp, msg, ocb);
    CGIrcLogBase *log = ircLogByFileId(id);
    if (log) {
        if (ocb->client.m_readBuffer) {
            if (ircTraceLevel > 9)
                ircTrace("read: fID %d = log %s\n", id, log->name().c_str());
            CHBString file = log->fileName(0);
            int size = snprintf(ocb->client.m_readBuffer, ocb->client.m_readSize, "Log %s %sFID %d LID %d File '%s'\n",
                                log->name().c_str(), log->changed() ? "[modified] " : "", log->type(), log->id(),
                                file.c_str());
            if (size >= ocb->client.m_readSize)
                size = ocb->client.m_readSize - 1;
            else if (size < 0)
                size = 0;
            ocb->client.m_readOffset = 0;
            ocb->client.m_available = 0;
            if (size > ocb->base.offset) {
                size = min(msg->i.nbytes, (int)(size - ocb->base.offset));
                SETIOV(ctp->iov, ocb->client.m_readBuffer + ocb->base.offset, size);
                _IO_SET_READ_NBYTES(ctp, size);
                ocb->base.offset += size;
                return _RESMGR_NPARTS(1);
            }
            _IO_SET_READ_NBYTES(ctp, 0);
            return EOK;
        }
        if (ircTraceLevel > 0)
            ircTrace("read: readBuffer is NULL\n");
        return ENOMEM;
    }
    if (ircTraceLevel > 1)
        ircTrace("read: no log found for functionID %d\n", id);
    return EINVAL;
}

int readHandler(resmgr_context_t *ctp, io_read_t *msg, Ocb *ocb) __asm__("FUN_08043908");
int readHandler(resmgr_context_t *ctp, io_read_t *msg, Ocb *ocb)
{
    if (argumentMissing(ctp, msg, ocb))
        return EINVAL;
    if (ircTraceLevel > 3)
        ircTrace("read: [PID=%d TID=%d] offset= %lld, mode %d, requested bytes= %d\n", ctp->info.pid, ctp->info.tid,
                 ocb->base.offset, ocb->base.attr->mode, msg->i.nbytes);
    int nonblock;
    int status = iofunc_read_verify(ctp, msg, &ocb->base, &nonblock);
    if (status) {
        if (ircTraceLevel > 3)
            ircTrace("read: error: client has no read permission: %d\n", status);
        return status;
    }
    if (ircTraceLevel > 3)
        ircTrace("read: blocking: %s\n", nonblock ? "false" : "true");
    if (msg->i.xtype & _IO_XTYPE_MASK) {
        if (ircTraceLevel > 3)
            ircTrace("read: ENOSYS, reason: xtypes not supported!\n");
        return ENOSYS;
    }
    if (logFiles && S_ISDIR(ocb->base.attr->mode))
        return readDirectory(ctp, msg, ocb);
    if (logFiles && S_ISREG(ocb->base.attr->mode) && (ocb->base.attr->inode & 0xffff) > 0)
        return readLogFile(ctp, msg, ocb);
    unsigned int size =
        ocb->client.m_available < msg->i.nbytes ? ocb->client.m_available : msg->i.nbytes;
    if (size) {
        SETIOV(ctp->iov, ocb->client.m_readBuffer + ocb->client.m_readOffset, size);
        if (ircTraceLevel > 9)
            ircTrace("*read avail %d, off %d, toClient %d @ 0x%p\n", ocb->client.m_available, ocb->client.m_readOffset,
                     size, ocb->client.m_readBuffer + ocb->client.m_readOffset);
        _IO_SET_READ_NBYTES(ctp, size);
        ocb->client.m_readOffset += size;
        ocb->client.m_available -= size;
        if (ocb->client.m_available == 0)
            ocb->client.m_readOffset = 0;
    } else if (nonblock) {
        if (ircTraceLevel > 3)
            ircTrace("give client 0 bytes\n");
        return EAGAIN;
    } else if (ocb->client.m_error) {
        ocb->client.m_error = 0;
        return EAGAIN;
    } else {
        ocb->pending.rcvid = ctp->rcvid;
        ocb->pending.size = msg->i.nbytes;
        ocb->pending.waiting = 1;
        if (ircTraceLevel > 3)
            ircTrace("block client in read [revid %d]\n", ctp->rcvid);
        return _RESMGR_NOREPLY;
    }
    return _RESMGR_NPARTS(1);
}

int unblockHandler(resmgr_context_t *ctp, io_pulse_t *msg, Ocb *ocb) __asm__("FUN_08043b1c");
int unblockHandler(resmgr_context_t *ctp, io_pulse_t *msg, Ocb *ocb)
{
    int status = iofunc_unblock_default(ctp, msg, &ocb->base);
    if (status == _RESMGR_DEFAULT && ocb->pending.waiting) {
        if (ircTraceLevel > 9)
            ircTrace("irc_unblock rcvid %d\n", ocb->pending.rcvid);
        MsgReply(ocb->pending.rcvid, 0, 0, 0);
        ocb->pending.waiting = 0;
        status = _RESMGR_NOREPLY;
    }
    return status;
}

void notifyBlockedClients(CGIrcClient *client) __asm__("FUN_08043c08");
void notifyBlockedClients(CGIrcClient *client)
{
    if (client) {
        Ocb *ocb = (Ocb *)((char *)client - offsetof(Ocb, client));
        if (ircTraceLevel > 9)
            ircTrace("notifyBlockedClients: job %p, available %d bytes, pending %d\n", ocb->job, client->m_available,
                     ocb->pending.size);
        if (ocb->pending.waiting) {
            unsigned int size = ocb->pending.size;
            if (size > ocb->client.m_available)
                size = ocb->client.m_available;
            if (size) {
                if (ircTraceLevel > 9)
                    ircTrace("notifyBlockedClients: rcvid %d, size %d, (wants %d bytes)\n", ocb->pending.rcvid, size,
                             ocb->pending.size);
                MsgReply(ocb->pending.rcvid, size, ocb->client.m_readBuffer + ocb->client.m_readOffset, size);
                ocb->pending.waiting = 0;
                ocb->client.m_readOffset += size;
                ocb->client.m_available -= size;
                if (ocb->client.m_available == 0)
                    ocb->client.m_readOffset = 0;
            } else if (ocb->client.m_error) {
                if (ircTraceLevel > 9)
                    ircTrace("notifyBlockedClients: rcvid %d, no data to send, but because of error state %d: sending "
                             "state -1\n",
                             ocb->client.m_error);
                MsgReply(ocb->pending.rcvid, -1, 0, 0);
                ocb->pending.waiting = 0;
                ocb->client.m_error = 0;
            } else if (ircTraceLevel > 9)
                ircTrace("notifyBlockedClients: No data for client available!\n");
        } else if (ircTraceLevel > 9)
            ircTrace("notifyBlockedClients: No pending read!\n");
    }
}

int privateMessage(message_context_t *ctp, int code, unsigned flags, void *handle) __asm__("FUN_08043d14");
int privateMessage(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    if (ircTraceLevel > 3)
        ircTrace("received private message, type %d\n");
    return 0;
}

int timerPulse(message_context_t *ctp, int code, unsigned flags, void *handle) __asm__("FUN_08044414");

int runDevIrc(void *) __asm__("FUN_08043d7c");
int runDevIrc(void *)
{
    if (ircTraceLevel > 3)
        ircTrace("runDevIrc starting\n");
    logFiles = (runMode >> 1) & 1;
    if (logFiles && ircTraceLevel > 9)
        ircTrace("Logs are exposed as files under irc mount point (runmode = %d).\n", runMode);
    dispatch_t *dpp = dispatch_create();
    if (!dpp) {
        if (ircTraceLevel > 0)
            ircError("Unable to allocate dispatch handle.\n");
        return 1;
    }
    resmgr_attr_t attr;
    memset(&attr, 0, sizeof(attr));
    attr.nparts_max = 1;
    attr.msg_max_size = 2048;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connectFuncs, _RESMGR_IO_NFUNCS, &ioFuncs);
    ioFuncs.read = readHandler;
    ioFuncs.write = writeHandler;
    ioFuncs.devctl = ioDevctl;
    ioFuncs.unblock = unblockHandler;
    ioFuncs.stat = statHandler;
    connectFuncs.open = openHandler;
    iofunc_attr_init(&deviceAttr, logFiles ? S_IFCHR | 0777 : S_IFCHR | 0666, 0, 0);
    deviceAttr.mount = &ircMount;
    iofunc_attr_init(&fileAttr, S_IFREG | 0444, 0, 0);
    fileAttr.mount = &ircMount;
    iofunc_attr_init(&directoryAttr, S_IFDIR | 0555, 0, 0);
    directoryAttr.mount = &ircMount;
    if (resmgr_attach(dpp, &attr, "/dev/irc", _FTYPE_ANY, logFiles ? _RESMGR_FLAG_DIR : 0, &connectFuncs, &ioFuncs,
                      &deviceAttr) == -1) {
        if (ircTraceLevel > 0)
            ircError("Unable to attach name.\n");
        return 1;
    }
    if (message_attach(dpp, 0, 0x5000, 0x5010, privateMessage, 0) == -1) {
        if (ircTraceLevel > 0)
            ircError("Unable to attach to private message range.\n");
        return 1;
    }
    struct sigevent event;
    struct _itimer itime;
    if (memoryLogSeconds > 0 || autoStoreSeconds > 0) {
        event.sigev_code = pulse_attach(dpp, MSG_FLAG_ALLOC_PULSE, 0, timerPulse, 0);
        if (event.sigev_code == -1) {
            if (ircTraceLevel > 0)
                ircError("Unable to attach memory timer pulse.\n");
            return 1;
        }
    }
    event.sigev_coid = message_connect(dpp, MSG_FLAG_SIDE_CHANNEL);
    if (event.sigev_coid == -1) {
        if (ircTraceLevel > 0)
            ircError("Unable to attach to channel.\n");
        return 1;
    }
    if (memoryLogSeconds > 0) {
        event.sigev_notify = SIGEV_PULSE;
        event.sigev_priority = -1;
        event.sigev_value.sival_int = 1;
        int timer = TimerCreate(CLOCK_MONOTONIC, &event);
        if (timer == -1) {
            if (ircTraceLevel > 0)
                ircError("Unable to attach channel and connection for memory update timer.\n");
            return 1;
        }
        itime.nsec = memoryLogSeconds * 1000000000LL;
        itime.interval_nsec = itime.nsec;
        TimerSettime(timer, 0, &itime, 0);
        if (ircTraceLevel > 9)
            ircTrace("Memory Update Timer started [update each %d seconds].\n", memoryLogSeconds);
    }
    if (autoStoreSeconds > 0) {
        event.sigev_notify = SIGEV_PULSE;
        event.sigev_priority = -1;
        event.sigev_value.sival_int = 2;
        int timer = TimerCreate(CLOCK_MONOTONIC, &event);
        if (timer == -1) {
            if (ircTraceLevel > 0)
                ircError("Unable to attach channel and connection for autostore timer.\n");
            return 1;
        }
        itime.nsec = autoStoreSeconds * 1000000000LL;
        itime.interval_nsec = itime.nsec;
        TimerSettime(timer, 0, &itime, 0);
        if (ircTraceLevel > 9)
            ircTrace("Autostore Timer started [each %d seconds].\n", autoStoreSeconds);
    }
    dispatch_context_t *ctp = dispatch_context_alloc(dpp);
    if (runMode & 1) {
        if (procmgr_daemon(0, PROCMGR_DAEMON_NOCHDIR | PROCMGR_DAEMON_NOCLOSE | PROCMGR_DAEMON_NODEVNULL) == -1) {
            if (ircTraceLevel > 0)
                ircError("procmgr_deamon failed\n");
        } else if (ircTraceLevel > 9)
            ircTrace("now running as deamon.\n");
    }
    int fd = open("/dev/shmem/dev-irc-ready", O_CREAT | O_RDWR, 0666);
    if (fd)
        close(fd);
    while (ircRunning()) {
        ctp = dispatch_block(ctp);
        if (!ctp) {
            if (ircTraceLevel > 0)
                ircError("block error\n");
            break;
        }
        dispatch_handler(ctp);
    }
    if (ircTraceLevel > 3)
        ircTrace("shutting down resource manager.\n");
    if (autoStoreOnShutdown) {
        if (ircTraceLevel > 3)
            ircTrace("auto storing on shutdown....\n");
        int status = ircWriteLogs(0xfff);
        if (ircTraceLevel > 3)
            ircTrace("auto store returns %d\n", status);
    }
    return 0;
}

int ircStart(CHBConfig *config, int thread)
{
    if (!config)
        hbAssertFailed(1251, ircSourceFile);
    runMode = config->value("RunMode", 0);
    memoryLogSeconds = config->value("MemoryLogTimerSeconds", 0);
    autoStoreSeconds = config->value("AutoStoreTimerSeconds", 0);
    autoStoreOnShutdown = config->value("AutoStoreOnShutdown", 0) != 0;
    writeCacheSize = config->value("writeCacheSize", 0x4b000);
    if (ircTraceLevel > 7)
        ircTrace("writeCacheSize %d\n", writeCacheSize);
    if (autoStoreOnShutdown)
        ircWatchShutdown();
    if (!thread)
        return runDevIrc(0);
    ircStartThread(runDevIrc, 0, config);
    return 0;
}

template int CGIrcRingBuffer<E08043d44>::add(const E08043d44 *e);
template int CGIrcLog<E08043d44>::add(const E08043d44 &e);

int timerPulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    if (ctp) {
        int id = ctp->msg->pulse.value.sival_int;
        switch (id) {
        case 2: {
            if (ircTraceLevel > 3)
                ircTrace("auto storing....\n");
            int status = ircWriteLogs(0xfff);
            if (ircTraceLevel > 3)
                ircTrace("auto store returns state %d\n", status);
            break;
        }
        case 1: {
            CGIrcLogBase *log = ircLogByType(0x40a);
            if (log) {
                struct stat st;
                if (stat("/proc", &st) != -1) {
                    E08043d44 entry;
                    E08043d44Fields &e = (E08043d44Fields &)entry;
                    e.m_time = ircSlogTime();
                    e.m_source = ircSource;
                    e.m_10 = st.st_size / 1024;
                    e.m_12 = 0;
                    if (ircTraceLevel > 8)
                        ircTrace("memory update timer: Free %u, MaxBock %u ticks: %d timerid: %d \n", e.m_10, e.m_12,
                                 e.m_time, e.m_source);
                    ((CGIrcLog<E08043d44> *)log)->add(entry);
                } else if (ircTraceLevel > 0)
                    ircTrace("::stats(\"/proc\") failed. No memory log possible.\n");
            }
            break;
        }
        default:
            if (ircTraceLevel > 0)
                ircTrace("unknown timer id %d\n", id);
        }
    }
    return 0;
}
