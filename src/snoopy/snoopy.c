/* cflags: -Os -fno-strict-aliasing -fno-rerun-cse-after-loop */
#define _FILE_OFFSET_BITS 32
struct monitored_path;
struct file;
#define IOFUNC_ATTR_T struct monitored_path
#define IOFUNC_OCB_T struct file
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <stdarg.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>
#include <utime.h>
#include <signal.h>
#include <share.h>
#include <stddef.h>
#include <devctl.h>
#include <pthread.h>
#include <process.h>
#include <sys/stat.h>
#include <sys/neutrino.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/procmgr.h>
#include <sys/procfs.h>
#include <sys/netmgr.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include <sys/trace.h>
#include <sys/mount.h>
#include <sys/queue.h>
#include <termios.h>
#include <sys/dcmd_blk.h>
#include <sys/dcmd_cam.h>
#include <sys/dcmd_chr.h>

#define DCMD_ALL_GETFLAGS 0x40040101
#define DCMD_ALL_SETFLAGS 0x80040102
#define DCMD_ALL_GETMOUNTFLAGS 0x40040103
#define DCMD_ALL_GETOWN 0x40040104
#define DCMD_ALL_SETOWN 0x80040105
#define DCMD_BLK_PARTITION 0x40100201
#define DCMD_FSYS_STATS 0x4100020b
#define DCMD_MEM_PARTINFO 0x40340901
#define DCMD_MEM_ERASE 0x80080902
#define DCMD_ETFS_STOP 0x964
#define DCMD_ETFS_START 0x965
#define DCMD_ETFS_ERASE 0x966
#define DCMD_ETFS_FORMAT 0x967
#define DCMD_ETFS_DEFRAG 0x968
#define DCMD_ETFS_INFO 0x40a80969

#define EVENT_OPEN 0x1
#define EVENT_UNLINK 0x2
#define EVENT_RENAME 0x4
#define EVENT_MKNOD 0x8
#define EVENT_READLINK 0x10
#define EVENT_LINK 0x20
#define EVENT_READ 0x40
#define EVENT_WRITE 0x80
#define EVENT_CLOSE 0x100
#define EVENT_STAT 0x200
#define EVENT_NOTIFY 0x400
#define EVENT_DEVCTL 0x800
#define EVENT_PATHCONF 0x1000
#define EVENT_LSEEK 0x2000
#define EVENT_CHMOD 0x4000
#define EVENT_CHOWN 0x8000
#define EVENT_UTIME 0x10000
#define EVENT_FDINFO 0x20000
#define EVENT_LOCK 0x40000
#define EVENT_SPACE 0x80000
#define EVENT_MMAP 0x100000
#define EVENT_MSG 0x200000
#define EVENT_SYNC 0x400000
#define EVENT_UNBLOCK 0x10000000
#define EVENT_REMOTE 0x20000000
#define EVENT_ALL 0x7fffffff

#define OUTPUT_STDOUT 0
#define OUTPUT_STDERR 1
#define OUTPUT_SLOG 2
#define OUTPUT_DEVTTY 3
#define OUTPUT_KEV 4

#define PATH_FREE 0
#define PATH_ARGUMENT 1
#define PATH_MOUNTED 2

#define LINE_SIZE 0x404
#define CLIENTS 32

struct token {
    const char *name;
    int value;
};

struct file {
    iofunc_ocb_t ocb;
    LIST_ENTRY(file) link;
    char *path;
    int fd;
    int tid;
};

struct monitored_path {
    iofunc_attr_t attr;
    int id;
    LIST_HEAD(, file) files;
    int state;
    char path[260];
};

struct client {
    int pid;
    char *name;
};

struct context {
    iofunc_mount_t mount;
    int mount_id;
    short attempts_only;
    short header;
    short as_client;
    short client_names;
    int output;
    unsigned events;
    int severity;
    unsigned code;
    FILE *file;
    int last_path;
    struct monitored_path *paths;
    dispatch_t *dispatch;
    resmgr_attr_t resmgr;
    thread_pool_attr_t pool_attr;
    resmgr_connect_funcs_t connect;
    resmgr_io_funcs_t io;
    resmgr_connect_funcs_t mount_connect;
    iofunc_funcs_t funcs;
    struct client clients[CLIENTS];
    pthread_mutex_t mutex;
    pthread_attr_t thread_attr;
    thread_pool_t *pool;
    pthread_key_t buffer_key;
    pthread_key_t buffer_size_key;
};

const struct token output_tokens[] = {
    {"stdout", OUTPUT_STDOUT},
    {"stderr", OUTPUT_STDERR},
    {"slog", OUTPUT_SLOG},
    {"devtty", OUTPUT_DEVTTY},
    {"kev", OUTPUT_KEV},
    {NULL, 0},
};

const struct token severity_tokens[] = {
    {"shutdown", _SLOG_SHUTDOWN},
    {"critical", _SLOG_CRITICAL},
    {"error", _SLOG_ERROR},
    {"warning", _SLOG_WARNING},
    {"notice", _SLOG_NOTICE},
    {"info", _SLOG_INFO},
    {"debug1", _SLOG_DEBUG1},
    {"debug2", _SLOG_DEBUG2},
    {NULL, 0},
};

const struct token event_tokens[] = {
    {"open", EVENT_OPEN},
    {"unlink", EVENT_UNLINK},
    {"rename", EVENT_RENAME},
    {"mknod", EVENT_MKNOD},
    {"readlink", EVENT_READLINK},
    {"link", EVENT_LINK},
    {"read", EVENT_READ},
    {"write", EVENT_WRITE},
    {"close", EVENT_CLOSE},
    {"stat", EVENT_STAT},
    {"notify", EVENT_NOTIFY},
    {"devctl", EVENT_DEVCTL},
    {"pathconf", EVENT_PATHCONF},
    {"lseek", EVENT_LSEEK},
    {"chmod", EVENT_CHMOD},
    {"chown", EVENT_CHOWN},
    {"utime", EVENT_UTIME},
    {"fdinfo", EVENT_FDINFO},
    {"lock", EVENT_LOCK},
    {"space", EVENT_SPACE},
    {"mmap", EVENT_MMAP},
    {"msg", EVENT_MSG},
    {"sync", EVENT_SYNC},
    {"all", EVENT_ALL},
    {NULL, 0},
};

extern char *__progname;

int signalled;

void fail(const char *format, ...)
{
    va_list args;

    fprintf(stderr, "%s: ", __progname);
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
    fputc('\n', stderr);
    exit(EXIT_FAILURE);
}

void lock_context(struct context *context, int lock)
{
    (lock ? pthread_mutex_lock : pthread_mutex_unlock)(&context->mutex);
}

char *client_name(struct context *context, struct _msg_info *info, char *name)
{
    struct {
        procfs_debuginfo info;
        char path[256];
    } debug;
    char path[32];
    struct client *client;
    const char *base;
    int fd;

    if (!context->client_names) {
        *name = '\0';
        return name;
    }
    if (ND_NODE_CMP(info->nd, ND_LOCAL_NODE)) {
        *name = '\0';
        return name;
    }
    if (info->pid == 1)
        return strcpy(name, "procnto");
    lock_context(context, 1);
    client = &context->clients[info->pid % CLIENTS];
    if (client->pid != info->pid) {
        sprintf(path, "/proc/%d", info->pid);
        sprintf(path, "/proc/%d", info->pid);
        base = "";
        if ((fd = open(path, O_ACCMODE | O_NOCTTY | O_CLOEXEC)) != -1) {
            if (devctl(fd, DCMD_PROC_MAPDEBUG_BASE, &debug, sizeof(debug), NULL) == EOK) {
                if ((base = strrchr(debug.info.path, '/')) != NULL)
                    ++base;
                else
                    base = debug.info.path;
            }
            close(fd);
            client->pid = info->pid;
            free(client->name);
            client->name = strdup(base);
        }
    } else {
        base = client->name;
    }
    strcpy(name, base);
    lock_context(context, 0);
    return name;
}

void log_event(struct context *context, unsigned event, resmgr_context_t *ctp, const char *operation,
               const char *path, int status, const char *format, ...)
{
    va_list args;
    struct tm tm;
    char line[LINE_SIZE + sizeof("...")];
    char name[256];
    time_t now;
    char *text;
    unsigned length;

    if (!(context->events & event))
        return;
    text = line;
    va_start(args, format);
    length = 0;
    *text = '\0';
    if (context->output != OUTPUT_SLOG && context->header) {
        time(&now);
        length = strftime(line, LINE_SIZE, "%h %d %T", localtime_r(&now, &tm));
        if (length < LINE_SIZE)
            length += snprintf(line + length, LINE_SIZE - length, "    %d %5d   %3d ", context->severity,
                               _SLOG_GETMAJOR(context->code), _SLOG_GETMINOR(context->code));
    }
    if (length < LINE_SIZE)
        length += snprintf(line + length, LINE_SIZE - length, "%d,%d,%s,", ctp->info.pid, ctp->info.tid,
                           client_name(context, &ctp->info, name));
    if (length < LINE_SIZE)
        length += snprintf(line + length, LINE_SIZE - length, "%s,%s,%s", operation, path, strerror(status));
    if (length < LINE_SIZE)
        length += vsnprintf(line + length, LINE_SIZE - length, format, args);
    if (length >= LINE_SIZE)
        strcpy(line + LINE_SIZE - 3, "...");
    switch (context->output) {
    case OUTPUT_STDOUT:
        fprintf(stdout, "%s\n", line);
        break;
    case OUTPUT_STDERR:
        fprintf(stderr, "%s\n", line);
        break;
    case OUTPUT_SLOG:
        slogf(context->code, context->severity, "%s", line);
        break;
    case OUTPUT_DEVTTY:
        fprintf(context->file, "%s\n", line);
        break;
    case OUTPUT_KEV:
        TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 109, line);
        break;
    }
    va_end(args);
}

const char *file_type_name(mode_t mode)
{
    switch (mode & S_IFMT) {
    case S_IFIFO:
        return "fifo";
    case S_IFCHR:
        return "chr";
    case S_IFDIR:
        return "dir";
    case S_IFNAM:
        return "name";
    case S_IFBLK:
        return "blk";
    case S_IFREG:
        return "file";
    case S_IFLNK:
        return "link";
    case S_IFSOCK:
        return "sock";
    }
    return "";
}

char *ioflag_name(int ioflag, char *name)
{
    char *p = name;

    if (ioflag & _IO_FLAG_RD)
        *p++ = 'r';
    if (ioflag & _IO_FLAG_WR)
        *p++ = 'w';
    if (ioflag & O_APPEND)
        *p++ = 'a';
    if (ioflag & O_TRUNC)
        *p++ = 't';
    if (ioflag & O_CREAT)
        *p++ = 'c';
    if (ioflag & (O_SYNC | O_DSYNC))
        *p++ = 's';
    *p = '\0';
    return name;
}

const char *devctl_name(int dcmd)
{
    switch (dcmd) {
    case DCMD_ALL_GETFLAGS:
        return "ALL_GETFLAGS";
    case DCMD_ALL_SETFLAGS:
        return "ALL_SETFLAGS";
    case DCMD_ALL_GETMOUNTFLAGS:
        return "ALL_GETMOUNTFLAGS";
    case DCMD_ALL_GETOWN:
        return "ALL_GETOWN";
    case DCMD_ALL_SETOWN:
        return "ALL_SETOWN";
    case DCMD_BLK_PARTITION:
        return "BLK_PARTENTRY";
    case DCMD_BLK_FORCE_RELEARN:
        return "FSYS_FORCE_RELEARN";
    case DCMD_FSYS_STATS:
        return "FSYS_STATISTICS";
    case DCMD_FSYS_STATVFS:
        return "FSYS_STATVFS";
    case DCMD_FSYS_PREGROW_FILE:
        return "FSYS_PREGROW_FILE";
    case DCMD_FSYS_DIRECT_IO:
        return "FSYS_DIRECT_IO";
    case DCMD_FSYS_MOUNTED_ON:
        return "FSYS_MOUNTED_ON";
    case DCMD_FSYS_MOUNTED_AT:
        return "FSYS_MOUNTED_AT";
    case DCMD_FSYS_MOUNTED_BY:
        return "FSYS_MOUNTED_BY";
    case DCMD_FSYS_FILE_FLAGS:
        return "FSYS_FILE_FLAGS";
    case DCMD_CAM_DEVINFO:
        return "CAM_DEVINFO";
    case DCMD_CAM_EJECT_MEDIA:
        return "CAM_EJECT_MEDIA";
    case DCMD_CAM_MEDIA_REMOVABLE:
        return "CAM_MEDIA_REMOVABLE";
    case DCMD_CAM_PASS_THRU:
        return "CAM_PASS_THRU";
    case DCMD_CAM_CDROMREAD:
        return "CAM_CDROMREAD";
    case DCMD_CHR_TCGETATTR:
        return "CHR_TCGETATTR";
    case DCMD_CHR_TCSETATTR:
        return "CHR_TCSETATTR";
    case DCMD_CHR_TCGETPGRP:
        return "CHR_TCGETPGRP";
    case DCMD_CHR_TCSETPGRP:
        return "CHR_TCSETPGRP";
    case DCMD_CHR_TCGETSID:
        return "CHR_TCGETSID";
    case DCMD_CHR_TCSETSID:
        return "CHR_TCSETSID";
    case DCMD_CHR_TTYINFO:
        return "CHR_TTYINFO";
    case DCMD_CHR_ISATTY:
        return "CHR_ISATTY";
    case DCMD_CHR_GETSIZE:
        return "CHR_GETSIZE";
    case DCMD_CHR_SETSIZE:
        return "CHR_SETSIZE";
    case DCMD_CHR_ISCHARS:
        return "CHR_ISCHARS";
    case DCMD_MEM_PARTINFO:
        return "MEM_PARTINFO";
    case DCMD_MEM_ERASE:
        return "MEM_ERASE";
    case DCMD_ETFS_STOP:
        return "ETFS_STOP";
    case DCMD_ETFS_START:
        return "ETFS_START";
    case DCMD_ETFS_ERASE:
        return "ETFS_ERASE";
    case DCMD_ETFS_FORMAT:
        return "ETFS_FORMAT";
    case DCMD_ETFS_DEFRAG:
        return "ETFS_DEFRAG";
    case DCMD_ETFS_INFO:
        return "ETFS_INFO";
    }
    return "";
}

const char *lock_name(int command, int type)
{
    if (command == F_SETLK || command == F_SETLKW) {
        switch (type) {
        case F_RDLCK:
            return "read-lock";
        case F_WRLCK:
            return "write-lock";
        case F_UNLCK:
            return "unlock";
        }
    } else if (command == F_GETLK) {
        switch (type) {
        case F_RDLCK:
            return "is read-locked";
        case F_WRLCK:
            return "is write-locked";
        case F_UNLCK:
            return "not locked";
        }
    }
    return "";
}

int xtype_size(int xtype)
{
    switch (xtype & _IO_XTYPE_MASK) {
    case _IO_XTYPE_READCOND:
        return sizeof(struct _xtype_readcond);
    case _IO_XTYPE_OFFSET:
        return sizeof(struct _xtype_offset);
    }
    return 0;
}

void impersonate(struct context *context, resmgr_context_t *ctp, int ioflag)
{
    struct _client_info info;

    if (context->as_client) {
        if (ctp != NULL) {
            iofunc_client_info(ctp, ioflag, &info);
            lock_context(context, 1);
            setgroups(info.cred.ngroups, info.cred.grouplist);
            setegid(info.cred.egid);
            seteuid(info.cred.euid);
        } else {
            seteuid(0);
            setegid(0);
            setgroups(0, NULL);
            lock_context(context, 0);
        }
    }
}

int is_remote(struct context *context, resmgr_context_t *ctp)
{
    char node[128];

    if (ND_NODE_CMP(ctp->info.nd, ND_LOCAL_NODE)) {
        netmgr_ndtostr(ND2S_DIR_HIDE | ND2S_QOS_HIDE | ND2S_NAME_SHOW | ND2S_DOMAIN_SHOW, ctp->info.nd, node, sizeof(node));
        log_event(context, EVENT_REMOTE, ctp, "REMOTE", node, 300, "");
        return 1;
    }
    return 0;
}

struct monitored_path *find_path(struct context *context, resmgr_context_t *ctp)
{
    if (ctp->id >= 0 && ctp->id <= context->last_path && context->paths[ctp->id].state != PATH_FREE)
        return &context->paths[ctp->id];
    return NULL;
}

int message_complete(struct context *context, struct _io_connect *connect)
{
    return offsetof(struct _io_connect, path) + 4 + connect->path_len
        + (connect->extra_type ? connect->extra_len : 0) <= context->resmgr.msg_max_size;
}

char *build_path(struct monitored_path *entry, struct _io_connect *connect, char *path)
{
    int length;

    length = connect->path[0] == '\0'
        ? strlen(strcpy(path, entry->path))
        : sprintf(path, "%s%s%s", entry->path, strcmp(entry->path, "/") ? "/" : "", connect->path);
    if (connect->eflag & _IO_CONNECT_EFLAG_DIR)
        strcpy(path + length++, "/");
    if (connect->eflag & _IO_CONNECT_EFLAG_DOT)
        strcpy(path + length++, ".");
    return path;
}

int grow_paths(struct context *context, int id)
{
    int last = context->last_path;
    struct monitored_path *old;
    struct monitored_path *paths;
    int i;

    if (last <= id) {
        old = context->paths;
        if ((paths = realloc(old, (id + 1) * sizeof(*paths))) == NULL)
            return 0;
        context->paths = paths;
        context->last_path = id;
        for (i = 0; i < id; ++i) {
            if (i > last) {
                paths[i].state = PATH_FREE;
                LIST_INIT(&paths[i].files);
            } else if (paths != old && LIST_FIRST(&paths[i].files) != NULL) {
                LIST_FIRST(&paths[i].files)->link.le_prev = &LIST_FIRST(&paths[i].files);
            }
        }
    }
    return 1;
}

int monitor_path(struct context *context, const char *name, int state)
{
    char path[256];
    struct monitored_path *entry;
    int status = ENAMETOOLONG;
    int length;
    int id;

    if (strlen(name) <= sizeof(path) - 3) {
        length = sprintf(path, "%s%s", *name != '/' ? "/" : "", name);
        if (length != 1 && path[length - 1] == '/')
            path[length - 1] = '\0';
        if ((id = resmgr_attach(context->dispatch, &context->resmgr, path, _FTYPE_ANY,
                                _RESMGR_FLAG_BEFORE | _RESMGR_FLAG_DIR, &context->connect, &context->io,
                                (void *)context)) != -1) {
            if (grow_paths(context, id)) {
                entry = &context->paths[id];
                iofunc_attr_init(&entry->attr, 0, NULL, NULL);
                entry->attr.mount = &context->mount;
                entry->id = id;
                LIST_INIT(&entry->files);
                entry->state = state;
                strcpy(entry->path, path);
                return EOK;
            } else {
                status = ENOMEM;
                resmgr_detach(context->dispatch, id, 0);
            }
        } else {
            status = errno;
        }
    }
    return status;
}

int release_path(struct context *context, struct monitored_path *entry)
{
    resmgr_detach(context->dispatch, entry->id, _RESMGR_DETACH_CLOSE);
    entry->state = PATH_FREE;
    return EOK;
}

int log_attempt(struct context *context, resmgr_context_t *ctp, struct monitored_path *entry,
                struct _io_connect *connect)
{
    char path[1024];
    const char *operation;
    unsigned event;

    if (!context->attempts_only)
        return 0;
    switch (connect->subtype) {
    default:
        event = EVENT_OPEN;
        operation = "OPEN";
        break;
    case _IO_CONNECT_UNLINK:
        event = EVENT_UNLINK;
        operation = "UNLINK";
        break;
    case _IO_CONNECT_RENAME:
        event = EVENT_RENAME;
        operation = "RENAME";
        break;
    case _IO_CONNECT_MKNOD:
        event = EVENT_MKNOD;
        operation = "MKNOD";
        break;
    case _IO_CONNECT_READLINK:
        event = EVENT_READLINK;
        operation = "READLINK";
        break;
    case _IO_CONNECT_LINK:
        event = EVENT_LINK;
        operation = connect->extra_type == _IO_CONNECT_EXTRA_SYMLINK ? "SYMLINK " : "LINK";
        break;
    }
    log_event(context, event, ctp, operation, build_path(entry, connect, path), -1, "");
    return 1;
}

struct file *ocb_alloc(resmgr_context_t *ctp, struct monitored_path *entry)
{
    struct context *context = (struct context *)entry->attr.mount;
    struct file *file;

    if ((file = calloc(1, sizeof(*file))) != NULL) {
        file->ocb.attr = entry;
        file->path = NULL;
        file->fd = -1;
        file->tid = -1;
        lock_context(context, 1);
        LIST_INSERT_HEAD(&entry->files, file, link);
        lock_context(context, 0);
    } else {
        errno = ENFILE;
    }
    return file;
}

void ocb_release(struct file *file)
{
    struct monitored_path *entry = file->ocb.attr;
    struct context *context = (struct context *)entry->attr.mount;

    lock_context(context, 1);
    LIST_REMOVE(file, link);
    if (entry->state == PATH_FREE && LIST_EMPTY(&entry->files))
        release_path(context, entry);
    lock_context(context, 0);
    if (file->path != NULL)
        free(file->path);
    if (file->fd != -1)
        close(file->fd);
    free(file);
}

void *thread_buffer(struct context *context, unsigned size)
{
    void *buffer = pthread_getspecific(context->buffer_key);
    unsigned current = (unsigned)pthread_getspecific(context->buffer_size_key);

    if (buffer == NULL || current < size) {
        free(buffer);
        buffer = malloc(size);
        if (buffer == NULL)
            size = 0;
        pthread_setspecific(context->buffer_key, buffer);
        pthread_setspecific(context->buffer_size_key, (void *)size);
    }
    return buffer;
}

int connect_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
    struct context *context = (struct context *)handle;
    struct monitored_path *entry;
    struct file *file;
    char path[1024];
    char flags[8];
    int status;

    if (!message_complete(context, &msg->connect))
        return EMSGSIZE;
    if ((entry = find_path(context, ctp)) == NULL || is_remote(context, ctp)
        || log_attempt(context, ctp, entry, &msg->connect))
        return ENOSYS;
    if (build_path(entry, &msg->connect, path) == NULL)
        return ENOMEM;
    if ((file = context->mount.funcs->ocb_calloc(ctp, entry)) == NULL)
        return ENFILE;
    file->path = strdup(path);
    impersonate(context, ctp, msg->connect.ioflag);
    status = (file->fd = _connect(0, path, msg->connect.mode,
                             (msg->connect.ioflag & ~O_ACCMODE) | ((msg->connect.ioflag - 1) & O_ACCMODE),
                             msg->connect.sflag, _IO_CONNECT_OPEN, 0, msg->connect.access, msg->connect.file_type,
                             msg->connect.extra_type, msg->connect.extra_type ? msg->connect.extra_len : 0, extra,
                             0, NULL, NULL)) == -1 ? errno : EOK;
    impersonate(context, NULL, 0);
    if (status == EOK)
        iofunc_ocb_attach(ctp, msg, &file->ocb, &entry->attr, NULL);
    else
        context->mount.funcs->ocb_free(file);
    log_event(context, EVENT_OPEN, ctp, "OPEN", path, status, ",%s", ioflag_name(msg->connect.ioflag, flags));
    return status;
}

int connect_unlink(resmgr_context_t *ctp, io_unlink_t *msg, RESMGR_HANDLE_T *handle, void *reserved)
{
    struct context *context = (struct context *)handle;
    struct monitored_path *entry;
    char path[1024];
    int status;

    if (!message_complete(context, &msg->connect))
        return EMSGSIZE;
    if ((entry = find_path(context, ctp)) == NULL || is_remote(context, ctp)
        || log_attempt(context, ctp, entry, &msg->connect))
        return ENOSYS;
    if (build_path(entry, &msg->connect, path) == NULL)
        return ENOMEM;
    impersonate(context, ctp, msg->connect.ioflag);
    status = (S_ISDIR(msg->connect.mode) ? rmdir(path) : unlink(path)) == -1 ? errno : EOK;
    impersonate(context, NULL, 0);
    log_event(context, EVENT_UNLINK, ctp, "UNLINK", path, status, "");
    return status;
}

int connect_rename(resmgr_context_t *ctp, io_rename_t *msg, RESMGR_HANDLE_T *handle, io_rename_extra_t *extra)
{
    struct context *context = (struct context *)handle;
    struct monitored_path *entry;
    char from[1024];
    char path[1024];
    int status;

    if (!message_complete(context, &msg->connect))
        return EMSGSIZE;
    if ((entry = find_path(context, ctp)) == NULL || is_remote(context, ctp)
        || log_attempt(context, ctp, entry, &msg->connect))
        return ENOSYS;
    sprintf(from, extra->path[0] == '\0' ? "%s" : "%s/%s", entry->path, extra->path);
    if (build_path(entry, &msg->connect, path) == NULL)
        return ENOMEM;
    impersonate(context, ctp, msg->connect.ioflag);
    status = rename(from, path) == -1 ? errno : EOK;
    impersonate(context, NULL, 0);
    log_event(context, EVENT_RENAME, ctp, "RENAME", path, status, ",%s", from);
    return status;
}

int connect_mknod(resmgr_context_t *ctp, io_mknod_t *msg, RESMGR_HANDLE_T *handle, void *reserved)
{
    struct context *context = (struct context *)handle;
    struct monitored_path *entry;
    char path[1024];
    int status;

    if (!message_complete(context, &msg->connect))
        return EMSGSIZE;
    if ((entry = find_path(context, ctp)) == NULL || is_remote(context, ctp)
        || log_attempt(context, ctp, entry, &msg->connect))
        return ENOSYS;
    if (build_path(entry, &msg->connect, path) == NULL)
        return ENOMEM;
    status = EOK;
    impersonate(context, ctp, msg->connect.ioflag);
    if (mknod(path, msg->connect.mode, msg->connect.file_type) == -1)
        status = errno;
    impersonate(context, NULL, 0);
    log_event(context, EVENT_MKNOD, ctp, "MKNOD", path, status, ",%s", file_type_name(msg->connect.mode));
    return status;
}

int connect_readlink(resmgr_context_t *ctp, io_readlink_t *msg, RESMGR_HANDLE_T *handle, void *reserved)
{
    struct context *context = (struct context *)handle;
    struct _io_connect_link_reply *reply = &msg->link_reply;
    struct monitored_path *entry;
    char path[1024];
    int length;
    int status;

    if (!message_complete(context, &msg->connect))
        return EMSGSIZE;
    if ((entry = find_path(context, ctp)) == NULL || is_remote(context, ctp)
        || log_attempt(context, ctp, entry, &msg->connect))
        return ENOSYS;
    if (build_path(entry, &msg->connect, path) == NULL)
        return ENOMEM;
    impersonate(context, ctp, msg->connect.ioflag);
    length = readlink(path, (char *)(reply + 1), ctp->msg_max_size - ctp->offset - sizeof(*reply));
    status = length == -1 ? errno : EOK;
    impersonate(context, NULL, 0);
    log_event(context, EVENT_READLINK, ctp, "READLINK", path, status, "");
    return status != EOK ? status : _RESMGR_PTR(ctp, reply, sizeof(*reply) + (reply->path_len = length) + 1);
}

int connect_link(resmgr_context_t *ctp, io_link_t *msg, RESMGR_HANDLE_T *handle, io_link_extra_t *extra)
{
    struct context *context = (struct context *)handle;
    struct monitored_path *entry;
    char path[1024];
    int status;

    if (!message_complete(context, &msg->connect))
        return EMSGSIZE;
    if ((entry = find_path(context, ctp)) == NULL || is_remote(context, ctp)
        || log_attempt(context, ctp, entry, &msg->connect))
        return ENOSYS;
    if (build_path(entry, &msg->connect, path) == NULL)
        return ENOMEM;
    switch (msg->connect.extra_type) {
    case _IO_CONNECT_EXTRA_LINK:
        impersonate(context, ctp, msg->connect.ioflag);
        status = flink(((struct file *)extra->ocb)->fd, path) == -1 ? errno : EOK;
        impersonate(context, NULL, 0);
        log_event(context, EVENT_LINK, ctp, "LINK", path, status, ",%s", ((struct file *)extra->ocb)->path);
        break;
    case _IO_CONNECT_EXTRA_SYMLINK:
        impersonate(context, ctp, msg->connect.ioflag);
        status = symlink(extra->path, path) == -1 ? errno : EOK;
        impersonate(context, NULL, 0);
        log_event(context, EVENT_LINK, ctp, "SYMLINK", path, status, ",%s", extra->path);
        break;
    default:
        return ENOSYS;
    }
    return status;
}

int connect_unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_HANDLE_T *handle, void *reserved)
{
    return _RESMGR_NOREPLY;
}

int connect_mount(resmgr_context_t *ctp, io_mount_t *msg, RESMGR_HANDLE_T *handle, io_mount_extra_t *extra)
{
    struct context *context = (struct context *)handle;
    struct monitored_path *entry;
    struct _client_info info;
    int status;

    if (!message_complete(context, &msg->connect))
        return EMSGSIZE;
    if (iofunc_client_info(ctp, msg->connect.ioflag, &info) != EOK || info.cred.euid != 0)
        return EPERM;
    lock_context(context, 1);
    if (msg->connect.extra_type == _IO_CONNECT_EXTRA_MOUNT && msg->connect.file_type == _FTYPE_MOUNT
        && strcmp(extra->extra.srv.type, "snoopy") == 0 && extra->extra.srv.ocb == NULL) {
        status = monitor_path(context, extra->extra.srv.special, PATH_MOUNTED);
    } else if (msg->connect.extra_type == _IO_CONNECT_EXTRA_MOUNT && msg->connect.file_type == _FTYPE_ANY
               && msg->connect.path[0] == '\0' && (extra->flags & _MOUNT_UNMOUNT)
               && (entry = find_path(context, ctp)) != NULL) {
        status = EPERM;
        if (entry->state == PATH_MOUNTED) {
            if (LIST_EMPTY(&entry->files) || (extra->flags & _MOUNT_FORCE)) {
                status = release_path(context, entry);
            } else {
                status = EOK;
                entry->state = PATH_FREE;
            }
        }
    } else {
        status = ENOSYS;
    }
    lock_context(context, 0);
    return status;
}

int handle_read(resmgr_context_t *ctp, io_read_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    void *xdata = &msg->i + 1;
    void *buffer;
    int nbytes;
    int status;

    if ((msg->i.combine_len & _IO_COMBINE_FLAG)
        || msg->i.nbytes > ctp->msg_max_size - ctp->offset - xtype_size(msg->i.xtype) - sizeof(msg->i)) {
        if ((buffer = thread_buffer(context, msg->i.nbytes)) == NULL)
            return ENOMEM;
    } else {
        buffer = (char *)msg + xtype_size(msg->i.xtype) + sizeof(msg->i);
    }
    if ((msg->i.xtype & _IO_XTYPE_MASK) == _IO_XTYPE_OFFSET)
        nbytes = pread(file->fd, buffer, msg->i.nbytes, ((struct _xtype_offset *)xdata)->offset);
    else if ((msg->i.xtype & _IO_XTYPE_MASK) == _IO_XTYPE_READCOND)
        nbytes = readcond(file->fd, buffer, msg->i.nbytes, ((struct _xtype_readcond *)xdata)->min,
                          ((struct _xtype_readcond *)xdata)->time, ((struct _xtype_readcond *)xdata)->timeout);
    else if (msg->i.xtype == _IO_XTYPE_NONE)
        nbytes = read(file->fd, buffer, msg->i.nbytes);
    else
        nbytes = _readx(file->fd, buffer, msg->i.nbytes, msg->i.xtype, NULL, 0);
    status = nbytes == -1 ? errno : EOK;
    log_event(context, EVENT_READ, ctp, "READ", file->path, status, ",%d/%d", status == EOK ? nbytes : 0,
              msg->i.nbytes);
    _RESMGR_STATUS(ctp, nbytes);
    if (status != EOK)
        return status;
    return _RESMGR_PTR(ctp, buffer, nbytes);
}

int handle_write(resmgr_context_t *ctp, io_write_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    void *xdata = &msg->i + 1;
    void *buffer;
    int nbytes;
    int status;

    if (msg->i.nbytes > ctp->msg_max_size - ctp->offset - xtype_size(msg->i.xtype) - sizeof(msg->i)) {
        if ((buffer = thread_buffer(context, msg->i.nbytes)) == NULL)
            return ENOMEM;
        if (resmgr_msgread(ctp, buffer, msg->i.nbytes, xtype_size(msg->i.xtype) + sizeof(msg->i)) == -1)
            return errno;
    } else {
        buffer = (char *)msg + xtype_size(msg->i.xtype) + sizeof(msg->i);
    }
    if ((msg->i.xtype & _IO_XTYPE_MASK) == _IO_XTYPE_OFFSET)
        nbytes = pwrite(file->fd, buffer, msg->i.nbytes, ((struct _xtype_offset *)xdata)->offset);
    else if (msg->i.xtype == _IO_XTYPE_NONE)
        nbytes = write(file->fd, buffer, msg->i.nbytes);
    else
        nbytes = _writex(file->fd, buffer, msg->i.nbytes, msg->i.xtype, NULL, 0);
    status = nbytes == -1 ? errno : EOK;
    log_event(context, EVENT_WRITE, ctp, "WRITE", file->path, status, ",%d/%d", status == EOK ? nbytes : 0,
              msg->i.nbytes);
    _RESMGR_STATUS(ctp, nbytes);
    return status;
}

int handle_close_ocb(resmgr_context_t *ctp, void *reserved, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;

    iofunc_attr_lock(&file->ocb.attr->attr);
    iofunc_ocb_detach(ctp, &file->ocb);
    iofunc_attr_unlock(&file->ocb.attr->attr);
    context->mount.funcs->ocb_free(file);
    return EOK;
}

int handle_stat(resmgr_context_t *ctp, io_stat_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    int status;

    status = fstat(file->fd, &msg->o);
    log_event(context, EVENT_STAT, ctp, "STAT", file->path, status, ",%s",
              status == EOK ? file_type_name(msg->o.st_mode) : "");
    if (status != EOK)
        return status;
    return _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o));
}

int handle_notify(resmgr_context_t *ctp, io_notify_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;

    log_event(context, EVENT_NOTIFY, ctp, "NOTIFY", file->path, ENOSYS, "");
    return ENOSYS;
}

int handle_devctl(resmgr_context_t *ctp, io_devctl_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    int dcmd = msg->i.dcmd;
    int combine = (msg->i.combine_len & _IO_COMBINE_FLAG) != 0;
    void *data;
    int status;

    if (!(dcmd & (_POSIX_DEVDIR_TO | _POSIX_DEVDIR_FROM))) {
        data = NULL;
    } else if (msg->i.nbytes <= ctp->msg_max_size - ctp->offset - sizeof(msg->i)) {
        data = _DEVCTL_DATA(msg->i);
    } else {
        if ((data = thread_buffer(context, msg->i.nbytes)) == NULL)
            return ENOMEM;
        if ((dcmd & _POSIX_DEVDIR_TO) && resmgr_msgread(ctp, data, msg->i.nbytes, sizeof(msg->i)) == -1)
            return errno;
    }
    impersonate(context, ctp, file->ocb.ioflag);
    status = devctl(file->fd, dcmd, data, msg->i.nbytes, &msg->o.ret_val);
    impersonate(context, NULL, 0);
    if (status == EOK && (dcmd & _POSIX_DEVDIR_FROM)
        && resmgr_msgwrite(ctp, data, msg->i.nbytes, sizeof(msg->o)) == -1)
        return errno;
    log_event(context, EVENT_DEVCTL, ctp, "DEVCTL", file->path, status, ",%08lx,%s", dcmd, devctl_name(dcmd));
    if (status != EOK || combine)
        return status;
    return _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o));
}

int handle_unblock(resmgr_context_t *ctp, io_pulse_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    struct _msg_info info;
    struct _server_info server;
    int rcvid;

    if (MsgInfo(ctp->rcvid, &info) == 0 && (info.flags & _NTO_MI_UNBLOCK_REQ) && file->tid != -1) {
        if (ConnectServerInfo(getpid(), file->fd, &server) == file->fd) {
            rcvid = (file->tid << 16) | (server.scoid & ~_NTO_SIDE_CHANNEL);
            MsgSendPulse(file->fd, ctp->info.priority, msg->code, rcvid);
            log_event(context, EVENT_UNBLOCK, ctp, "UNBLOCK", file->path, EOK, "");
        }
    }
    return _RESMGR_NOREPLY;
}

int handle_pathconf(resmgr_context_t *ctp, io_pathconf_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    int value;
    int status = EOK;

    if ((value = fpathconf(file->fd, msg->i.name)) == -1)
        status = errno;
    log_event(context, EVENT_PATHCONF, ctp, "PATHCONF", file->path, status, "");
    _RESMGR_STATUS(ctp, value);
    return status;
}

int handle_lseek(resmgr_context_t *ctp, io_lseek_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    int combine = (msg->i.combine_len & _IO_COMBINE_FLAG) != 0;
    int status;

    msg->o = lseek(file->fd, msg->i.offset, msg->i.whence);
    status = msg->o == -1 ? errno : EOK;
    log_event(context, EVENT_LSEEK, ctp, "LSEEK", file->path, status, ",%lld", status == EOK ? msg->o : 0);
    if (status != EOK || combine)
        return status;
    return _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o));
}

int handle_chmod(resmgr_context_t *ctp, io_chmod_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    int status = EOK;

    impersonate(context, ctp, file->ocb.ioflag);
    if (fchmod(file->fd, msg->i.mode) == -1)
        status = errno;
    impersonate(context, NULL, 0);
    log_event(context, EVENT_CHMOD, ctp, "CHMOD", file->path, status, ",%04o", msg->i.mode);
    return status;
}

int handle_chown(resmgr_context_t *ctp, io_chown_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    int status = EOK;

    impersonate(context, ctp, file->ocb.ioflag);
    if (fchown(file->fd, msg->i.uid, msg->i.gid) == -1)
        status = errno;
    impersonate(context, NULL, 0);
    log_event(context, EVENT_CHOWN, ctp, "CHOWN", file->path, status, ",%d:%d", msg->i.uid, msg->i.gid);
    return status;
}

int handle_utime(resmgr_context_t *ctp, io_utime_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    int status;

    impersonate(context, ctp, file->ocb.ioflag);
    status = futime(file->fd, msg->i.cur_flag ? NULL : &msg->i.times) == -1 ? errno : EOK;
    impersonate(context, NULL, 0);
    log_event(context, EVENT_UTIME, ctp, "UTIME", file->path, status, "");
    return status;
}

int handle_openfd(resmgr_context_t *ctp, io_openfd_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    struct _io_connect connect;
    struct file *copy;
    char flags[8];
    int status;

    memset(&connect, 0, sizeof(connect));
    connect.ioflag = msg->i.ioflag & (O_SETFLAG | O_TRUNC | O_ACCMODE);
    connect.sflag = msg->i.sflag;
    connect.access = file->ocb.ioflag & O_ACCMODE;
    if ((copy = context->mount.funcs->ocb_calloc(ctp, file->ocb.attr)) == NULL)
        return ENFILE;
    copy->path = strdup(file->path);
    impersonate(context, ctp, file->ocb.ioflag);
    copy->fd = sopenfd(file->fd, (msg->i.ioflag & ~O_ACCMODE) | ((msg->i.ioflag - 1) & O_ACCMODE),
                            msg->i.sflag);
    status = copy->fd == -1 ? errno : EOK;
    impersonate(context, NULL, 0);
    if (status == EOK)
        iofunc_ocb_attach(ctp, (io_open_t *)&connect, &copy->ocb, &file->ocb.attr->attr, NULL);
    else
        context->mount.funcs->ocb_free(copy);
    log_event(context, EVENT_OPEN, ctp, "OPENFD", file->path, status, ",%s", ioflag_name(connect.ioflag, flags));
    return status;
}

int handle_fdinfo(resmgr_context_t *ctp, io_fdinfo_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    int path_len = msg->i.path_len;
    int length;
    int status;

    status = (length = iofdinfo(file->fd, msg->i.flags, &msg->o.info, (char *)(&msg->o + 1),
                                ctp->msg_max_size - ctp->offset - sizeof(msg->o))) == -1 ? errno : EOK;
    log_event(context, EVENT_FDINFO, ctp, "FDINFO", file->path, status, "");
    _RESMGR_STATUS(ctp, length);
    return status != EOK ? status : _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + min(path_len, length));
}

int handle_lock(resmgr_context_t *ctp, io_lock_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    struct flock *flock = (struct flock *)((char *)msg + 12);
    int status = EOK;

    if (fcntl(file->fd, msg->i.subtype, flock) == -1)
        status = errno;
    log_event(context, EVENT_LOCK, ctp, "LOCK", file->path, status, ",%s",
              status == EOK ? lock_name(msg->i.subtype, flock->l_type) : "");
    if (status != EOK)
        return status;
    return _RESMGR_PTR(ctp, &msg->o, 0x2c);
}

int handle_space(resmgr_context_t *ctp, io_space_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    int combine = (msg->i.combine_len & _IO_COMBINE_FLAG) != 0;
    int status;

    status = MsgSend(file->fd, &msg->i, sizeof(msg->i), &msg->o, sizeof(msg->o)) == -1 ? errno : EOK;
    log_event(context, EVENT_SPACE, ctp, "SPACE", file->path, status, ",%lld", msg->o);
    if (status != EOK || combine)
        return status;
    return _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o));
}

int handle_mmap(resmgr_context_t *ctp, io_mmap_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    struct file *mapping;
    int status;

    iofunc_attr_lock(&file->ocb.attr->attr);
    status = iofunc_mmap(ctp, msg, &file->ocb, &file->ocb.attr->attr);
    if (status <= 0) {
        free(file->ocb.attr->attr.mmap_list);
        file->ocb.attr->attr.mmap_list = NULL;
        if ((mapping = _resmgr_ocb(ctp, &ctp->info)) != NULL) {
            mapping->path = strdup(file->path);
            mapping->fd = dup(file->fd);
        }
    }
    iofunc_attr_unlock(&file->ocb.attr->attr);
    log_event(context, EVENT_MMAP, ctp, "MMAP", file->path, status >= 0 ? status : EOK, "");
    return status;
}

int handle_msg(resmgr_context_t *ctp, io_msg_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;

    log_event(context, EVENT_MSG, ctp, "MSG", file->path, ENOSYS, "");
    return ENOSYS;
}

int handle_dup(resmgr_context_t *ctp, io_dup_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    char flags[8];

    log_event(context, EVENT_OPEN, ctp, "DUP", file->path, EOK, ",%s", ioflag_name(file->ocb.ioflag, flags));
    return EOK;
}

int handle_close_dup(resmgr_context_t *ctp, io_close_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;

    iofunc_close_dup_default(ctp, msg, &file->ocb);
    log_event(context, EVENT_CLOSE, ctp, "CLOSE", file->path, EOK, "");
    return EOK;
}

int handle_sync(resmgr_context_t *ctp, io_sync_t *msg, struct file *file)
{
    struct context *context = (struct context *)file->ocb.attr->attr.mount;
    int status;

    status = (msg->i.flag & O_SYNC ? fsync : fdatasync)(file->fd) == -1 ? errno : EOK;
    log_event(context, EVENT_SYNC, ctp, msg->i.flag & O_SYNC ? "FSYNC" : "FDATASYNC", file->path, status, "");
    return status;
}

int handle_lock_ocb(resmgr_context_t *ctp, void *reserved, struct file *file)
{
    file->tid = pthread_self() - 1;
    return EOK;
}

int handle_unlock_ocb(resmgr_context_t *ctp, void *reserved, struct file *file)
{
    file->tid = -1;
    return EOK;
}

void init_functions(struct context *context)
{
    memset(&context->connect, 0, sizeof(context->connect));
    context->connect.nfuncs = _RESMGR_CONNECT_NFUNCS;
    context->connect.open = connect_open;
    context->connect.unlink = connect_unlink;
    context->connect.rename = connect_rename;
    context->connect.mknod = connect_mknod;
    context->connect.readlink = connect_readlink;
    context->connect.link = connect_link;
    context->connect.unblock = connect_unblock;
    context->connect.mount = connect_mount;
    memset(&context->io, 0, sizeof(context->io));
    context->io.nfuncs = _RESMGR_IO_NFUNCS;
    context->io.read = handle_read;
    context->io.write = handle_write;
    context->io.close_ocb = handle_close_ocb;
    context->io.stat = handle_stat;
    context->io.notify = handle_notify;
    context->io.devctl = handle_devctl;
    context->io.unblock = handle_unblock;
    context->io.pathconf = handle_pathconf;
    context->io.lseek = handle_lseek;
    context->io.chmod = handle_chmod;
    context->io.chown = handle_chown;
    context->io.utime = handle_utime;
    context->io.openfd = handle_openfd;
    context->io.fdinfo = handle_fdinfo;
    context->io.lock = handle_lock;
    context->io.space = handle_space;
    context->io.mmap = handle_mmap;
    context->io.msg = handle_msg;
    context->io.dup = handle_dup;
    context->io.close_dup = handle_close_dup;
    context->io.lock_ocb = handle_lock_ocb;
    context->io.unlock_ocb = handle_unlock_ocb;
    context->io.sync = handle_sync;
    context->io.power = iofunc_power_default;
    memset(&context->mount_connect, 0, sizeof(context->mount_connect));
    context->mount_connect.nfuncs = _RESMGR_CONNECT_NFUNCS;
    context->mount_connect.mount = connect_mount;
    memset(&context->funcs, 0, sizeof(context->funcs));
    context->funcs.nfuncs = _IOFUNC_NFUNCS;
    context->funcs.ocb_calloc = ocb_alloc;
    context->funcs.ocb_free = ocb_release;
}

int init_dispatch(struct context *context)
{
    pthread_mutex_init(&context->mutex, NULL);
    pthread_key_create(&context->buffer_key, free);
    pthread_key_create(&context->buffer_size_key, NULL);
    if ((context->dispatch = dispatch_create()) == NULL)
        return errno;
    memset(&context->resmgr, 0, sizeof(context->resmgr));
    context->resmgr.nparts_max = 1;
    context->resmgr.msg_max_size = 2092;
    context->pool_attr.handle = context->dispatch;
    context->pool_attr.context_alloc = resmgr_context_alloc;
    context->pool_attr.context_free = resmgr_context_free;
    context->pool_attr.block_func = resmgr_block;
    context->pool_attr.unblock_func = resmgr_unblock;
    context->pool_attr.handler_func = resmgr_handler;
    context->pool_attr.attr = &context->thread_attr;
    context->pool_attr.lo_water = 1;
    context->pool_attr.hi_water = 3;
    context->pool_attr.increment = 1;
    context->pool_attr.maximum = 6;
    pthread_attr_init(&context->thread_attr);
    pthread_attr_setdetachstate(&context->thread_attr, PTHREAD_CREATE_DETACHED);
    pthread_attr_setstacksize(&context->thread_attr, 16384);
    memset(&context->mount, 0, sizeof(context->mount));
    context->mount.funcs = &context->funcs;
    if ((context->mount_id = resmgr_attach(context->dispatch, &context->resmgr, NULL, _FTYPE_MOUNT,
                                           _RESMGR_FLAG_DIR | _RESMGR_FLAG_FTYPEONLY, &context->mount_connect, NULL,
                                           (void *)context)) == -1)
        return errno;
    return EOK;
}

int find_token(const struct token *tokens, const char *name)
{
    const struct token *match = NULL;
    int length = strlen(name);

    for (; tokens->name != NULL; ++tokens) {
        if (strnicmp(name, tokens->name, length) == 0) {
            if (match != NULL)
                return tokens->name[length] == '\0' ? tokens->value : -1;
            match = tokens;
        }
    }
    return match != NULL ? match->value : -1;
}

char *copy_string(char *string)
{
    char *copy = strdup(string);

    return copy != NULL ? copy : string;
}

void on_signal(int signo)
{
    signalled = 1;
}

int main(int argc, char *argv[])
{
    struct context context;
    char *option;
    sigset_t signals;
    char *next;
    int value;

    context.attempts_only = 0;
    context.header = 0;
    context.client_names = 1;
    context.as_client = 1;
    context.events = -1;
    context.output = OUTPUT_STDERR;
    context.file = NULL;
    context.severity = _SLOG_INFO;
    context.paths = NULL;
    context.last_path = -1;
    context.code = _SLOG_SETCODE(10000, 0);
    memset(context.clients, 0, sizeof(context.clients));
    init_functions(&context);
    if ((value = init_dispatch(&context)) != EOK)
        fail("unable to initialise - %s", strerror(value));
    while ((value = getopt(argc, argv, ":chl:o:s")) != -1) {
        switch (value) {
        case 'c':
            context.as_client = 0;
            break;
        case 'h':
            context.header = 1;
            break;
        case 'l':
            option = copy_string(optarg);
            if ((next = strchr(option, ',')) != NULL)
                *next++ = '\0';
            if ((value = find_token(output_tokens, option)) == -1)
                fail("invalid token for '-%c'", optopt);
            context.output = value;
            if (next != NULL) {
                option = next;
                if ((next = strchr(option, ',')) != NULL)
                    *next++ = '\0';
                if ((value = find_token(severity_tokens, option)) == -1)
                    fail("invalid token for '-%c'", optopt);
                context.severity = value;
                if (next != NULL) {
                    value = strtol(next, &option, 0);
                    if (*option != '\0')
                        fail("invalid token for '-%c'", optopt);
                    context.code = _SLOG_SETCODE(value >> 12, value);
                }
            }
            break;
        case 'o':
            option = copy_string(optarg);
            while (option != NULL) {
                if ((next = strchr(option, ',')) != NULL)
                    *next++ = '\0';
                if ((value = find_token(event_tokens, option + (*option == '!'))) == -1)
                    fail("invalid token for '-%c'", optopt);
                context.events = *option == '!' ? context.events & ~value : context.events | value;
                option = next;
            }
            break;
        case 's':
            context.attempts_only = 1;
            break;
        case ':':
            fail("missing argument for '-%c'", optopt);
        case '?':
            fail("unknown option '-%c'", optopt);
        }
    }
    while (optind < argc) {
        if ((value = monitor_path(&context, argv[optind++], PATH_ARGUMENT)) != EOK)
            fail("unable to monitor - %s", strerror(value));
    }
    if (context.output == OUTPUT_DEVTTY) {
        if ((context.file = fopen("/dev/tty", "a")) == NULL)
            context.output = OUTPUT_STDERR;
    }
    procmgr_daemon(EXIT_SUCCESS, PROCMGR_DAEMON_NOCLOSE | PROCMGR_DAEMON_NODEVNULL);
    sigfillset(&signals);
    sigprocmask(SIG_SETMASK, &signals, NULL);
    if ((context.pool = thread_pool_create(&context.pool_attr, 0)) == NULL || thread_pool_start(context.pool) == -1)
        fail("unable to create thread pool - %s", strerror(errno));
    sigemptyset(&signals);
    sigaddset(&signals, SIGTERM);
    while (SignalWaitinfo(&signals, NULL) == -1)
        ;
    thread_pool_destroy(context.pool);
    return EXIT_SUCCESS;
}
