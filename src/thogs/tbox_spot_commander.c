/* cflags: -Os -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: spot_thread=0x08043f60 io_read=0x080440fc io_write=0x08044158 _tbox_spot_commander_initialize=0x080442c8 connect_funcs=0x08047498 io_funcs=0x080474bc _tbox_log_severity=0x08042dcc */
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <process.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/stat.h>
#include "tbox_log.h"
#include "tbox_spot_commander.h"

struct spot_device {
    iofunc_attr_t attr;
    iofunc_mount_t mount;
    int unit;
    dispatch_t *dispatch;
    dispatch_context_t *context;
    int number;
    struct spot_command *commands;
    const char *name;
};

static resmgr_connect_funcs_t connect_funcs;
static resmgr_io_funcs_t io_funcs;

static int io_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb);
static int io_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb);

static void *spot_thread(void *arg)
{
    struct spot_device *device = arg;
    const char *name = device->name;
    resmgr_attr_t attr;
    struct stat st;
    char path[1025];

    printf("function entry: resmgr_init <%s>\n", name);
    if (strncmp(name, "testclient", 11) != 0)
        return NULL;
    memset(path, 0, sizeof(path));
    sprintf(path, "%s/%s/%d", "/dev/spot", name, getpid());
    puts(path);
    if (stat(path, &st) != -1)
        exit(1);
    device->dispatch = dispatch_create();
    if (device->dispatch == NULL)
        exit(1);
    memset(&attr, 0, sizeof(attr));
    attr.nparts_max = 1;
    attr.msg_max_size = 2048;
    iofunc_attr_init(&device->attr, S_IFCHR | 0666, NULL, NULL);
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs, _RESMGR_IO_NFUNCS, &io_funcs);
    io_funcs.read = io_read;
    io_funcs.write = io_write;
    if (resmgr_attach(device->dispatch, &attr, path, _FTYPE_ANY, 0, &connect_funcs, &io_funcs, &device->attr) == -1)
        exit(1);
    device->context = dispatch_context_alloc(device->dispatch);
    for (;;) {
        device->context = dispatch_block(device->context);
        if (device->context == NULL) {
            _tbox_log_severity(1, "resmgr couldn't dispatch block device: %s: Reason %s", path, strerror(errno));
            exit(1);
        }
        dispatch_handler(device->context);
    }
}

static int io_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
    int status = ENOSYS;

    if (ctp != NULL && msg != NULL) {
        if (ocb != NULL) {
            status = iofunc_read_verify(ctp, msg, ocb, NULL);
            if (status != EOK)
                return status;
            if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
                return ENOSYS;
            puts("Use 'echo help' for available commands.");
        }
    }
    return status;
}

static int io_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
    int status = iofunc_write_verify(ctp, msg, ocb, NULL);

    if (status == EOK) {
        char *buffer;

        if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
            return ENOSYS;
        _IO_SET_WRITE_NBYTES(ctp, msg->i.nbytes);
        if (msg->i.nbytes <= ctp->info.msglen - ctp->offset - sizeof(msg->i) && ctp->info.msglen < ctp->msg_max_size) {
            buffer = (char *)(&msg->i + 1);
            buffer[msg->i.nbytes] = 0;
        } else {
            buffer = malloc(msg->i.nbytes + 1);
            resmgr_msgread(ctp, buffer, msg->i.nbytes, sizeof(msg->i));
            buffer[msg->i.nbytes] = 0;
        }
        if (msg->i.nbytes > 0)
            ocb->attr->flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
        if (ctp != NULL && msg != NULL && ocb != NULL) {
            char *command;
            char *args;
            struct spot_device *device;
            int i;

            if (buffer[msg->i.nbytes - 1] == '\n')
                buffer[msg->i.nbytes - 1] = 0;
            command = strtok(buffer, " ");
            args = strtok(NULL, "\\0");
            if (strcmp(command, "help") == 0)
                puts("Available commands:");
            device = (struct spot_device *)ocb->attr;
            for (i = 0; i < device->number; i++) {
                if (strcmp(command, "help") == 0) {
                    printf(" %s\n", device->commands[i].name);
                } else if (strcmp(device->commands[i].name, command) == 0) {
                    device->commands[i].func(args);
                    break;
                }
            }
        }
        return EOK;
    }
    return status;
}

int _tbox_spot_commander_initialize(const char *name, struct spot_command *commands, int number)
{
    struct spot_device *device = malloc(sizeof(*device));
    struct spot_command *copy;
    pthread_attr_t attr;
    int i;
    int error;

    if (device == NULL)
        return 0;
    memset(device, 0, sizeof(*device));
    copy = malloc(number * sizeof(*copy));
    for (i = 0; i < number; i++) {
        strncpy(copy[i].name, commands[i].name, sizeof(copy[i].name));
        copy[i].func = commands[i].func;
    }
    device->number = number;
    device->context = NULL;
    device->dispatch = NULL;
    device->commands = copy;
    device->name = name;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    error = pthread_create(NULL, &attr, spot_thread, device);
    if (error != 0) {
        pthread_attr_destroy(&attr);
        printf("_tbox_spot_commander_initialize(): %s", strerror(error));
    }
    return 1;
}
