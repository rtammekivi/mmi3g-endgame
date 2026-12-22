#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/iomsg.h>
#include "lvm.h"
#include "res_env_thread.h"

typedef struct io_comm {
    io_obj_t io;
    int f1c;
    int f20;
    struct stat st;
    res_env_thread_t *thread;
    res_comm_t *comm;
    volatile int closing;
    int oflag;
    io_trigger_t notify;
    pthread_mutex_t mutex;
} io_comm_t;

extern int io_comm_key_created __asm__("d_08070120");
extern pthread_key_t io_comm_key __asm__("d_08070dcc");

int io_comm_dev_wakeup(void *arg) __asm__("FUN_080554e0");
io_obj_t *io_comm_dev_open(io_comm_t *p_ioacdb, int oflag) __asm__("FUN_08055560");
int io_comm_dev_close(io_comm_t *p_ioacdb) __asm__("FUN_080556a0");
int io_comm_dev_seek(io_comm_t *p_ioacdb, int op, long long *pos) __asm__("FUN_08055780");
int io_comm_dev_write(io_comm_t *p_ioacdb, void *buf, int nbytes) __asm__("FUN_08055820");
int io_comm_dev_read(io_comm_t *p_ioacdb, void *buf, int nbytes) __asm__("FUN_080558c0");
int io_comm_dev_notify(io_comm_t *p_ioacdb, io_trigger_t *notify) __asm__("FUN_08055a40");
int io_comm_dev_stat(io_comm_t *p_ioacdb, struct stat *p_stat) __asm__("FUN_08055ae0");
int io_comm_dev_add(const char *path) __asm__("FUN_08055ba0");

int io_comm_dev_wakeup(void *arg)
{
    io_comm_t *p_ioacdb = arg;
    io_trigger_t notify;

    notify.input = NULL;
    pthread_mutex_lock(&p_ioacdb->mutex);
    if (p_ioacdb->notify.input != NULL) {
        notify.input = p_ioacdb->notify.input;
        notify.inputArg = p_ioacdb->notify.inputArg;
        notify.input(notify.inputArg);
        p_ioacdb->notify.input = NULL;
    }
    pthread_mutex_unlock(&p_ioacdb->mutex);
    return 0;
}

io_obj_t *io_comm_dev_open(io_comm_t *p_ioacdb, int oflag)
{
    io_comm_t *p_nioacdb = calloc(sizeof(*p_nioacdb), 1);
    pthread_mutexattr_t attr;

    LVM_TRACE(LVM_LOG_TRACE, 80, "iotrc: called (p_ioacdb @ 0x%p, p_nioacdb @ 0x%p)\n", p_ioacdb, p_nioacdb);
    LVM_TRACE(LVM_LOG_TRACE, 81, "iotrc: stat @ 0x%p\n", p_ioacdb->io.stat);
    *p_nioacdb = *p_ioacdb;
    p_nioacdb->oflag = oflag;
    pthread_mutexattr_init(&attr);
    pthread_mutex_init(&p_nioacdb->mutex, &attr);
    p_nioacdb->thread = res_env_thread_create();
    if (p_nioacdb->thread != NULL) {
        p_nioacdb->comm = res_env_thread_comm(p_nioacdb->thread);
        res_comm_set_notify(p_nioacdb->comm, io_comm_dev_wakeup, p_nioacdb);
    }
    return &p_nioacdb->io;
}

int io_comm_dev_close(io_comm_t *p_ioacdb)
{
    p_ioacdb->closing = -1;
    LVM_TRACE(LVM_LOG_ERROR, 118, "Waiting for I/O thread to terminate (%p)..\n", &p_ioacdb->closing);
    res_env_thread_destroy(p_ioacdb->thread);
    free(p_ioacdb->thread);
    pthread_mutex_destroy(&p_ioacdb->mutex);
    free(p_ioacdb);
    return 0;
}

int io_comm_dev_seek(io_comm_t *p_ioacdb, int op, long long *pos)
{
    int ret = 0;

    switch (op) {
    case 4:
        if (*(int *)pos != 0)
            p_ioacdb->oflag |= O_NONBLOCK;
        else
            p_ioacdb->oflag &= ~O_NONBLOCK;
        break;
    case 2:
        *pos = res_comm_output_avail(p_ioacdb->comm);
        break;
    case 3:
        *pos = res_comm_output_avail(p_ioacdb->comm);
        break;
    default:
        errno = ENOSYS;
        ret = -1;
        break;
    }
    return ret;
}

int io_comm_dev_write(io_comm_t *p_ioacdb, void *buf, int nbytes)
{
    char text[0x101];
    int done = 0;
    int size;

    if (nbytes < 0)
        return -1;
    while (nbytes > 0) {
        memset(text, 0, sizeof(text));
        size = min(nbytes, 0x100);
        memcpy(text, (char *)buf + done, size);
        text[size] = '\0';
        res_comm_input_puts(p_ioacdb->comm, text);
        nbytes -= size;
        done += size;
    }
    return done;
}

int io_comm_dev_read(io_comm_t *p_ioacdb, void *buf, int nbytes)
{
    int count = 0;
    int c;

    while (nbytes != 0) {
        c = res_comm_output_get(p_ioacdb->comm);
        if (c >= 0) {
            ((char *)buf)[count] = c;
            count++;
            nbytes--;
            if (count == nbytes || c == '\n')
                break;
        } else if (!(p_ioacdb->oflag & O_NONBLOCK)) {
            LVM_TRACE(LVM_LOG_NOTICE, 254, "blocking... (%d so far)\n", count);
            delay(100);
        } else {
            if (nbytes != 0)
                LVM_TRACE(LVM_LOG_INFO, 261, "nonblock, abort\n");
            break;
        }
    }
    LVM_TRACE(LVM_LOG_TRACE, 268, "returning %d byte\n", count);
    return count;
}

int io_comm_dev_notify(io_comm_t *p_ioacdb, io_trigger_t *notify)
{
    int ret = 0;

    if (res_comm_output_avail(p_ioacdb->comm)) {
        p_ioacdb->notify.input = NULL;
        ret = _NOTIFY_COND_INPUT;
    } else {
        pthread_mutex_lock(&p_ioacdb->mutex);
        if (notify != NULL)
            memcpy(&p_ioacdb->notify, notify, sizeof(*notify));
        pthread_mutex_unlock(&p_ioacdb->mutex);
    }
    return ret;
}

int io_comm_dev_stat(io_comm_t *p_ioacdb, struct stat *p_stat)
{
    LVM_TRACE(LVM_LOG_TRACE, 310, "iotrc: dir_stat called, p_ioacdb = 0x%p, p_stat = 0x%p!\n", p_ioacdb, p_stat);
    *p_stat = p_ioacdb->st;
    if (p_ioacdb->comm != NULL)
        p_stat->st_size = res_comm_output_avail(p_ioacdb->comm);
    return 0;
}

int io_comm_dev_add(const char *path)
{
    io_comm_t *p_nioacdb = calloc(sizeof(*p_nioacdb), 1);

    if (!io_comm_key_created) {
        pthread_key_create(&io_comm_key, NULL);
        io_comm_key_created = -1;
    }
    if (!LVM_BADPTR(p_nioacdb)) {
        p_nioacdb->io.open = (void *)io_comm_dev_open;
        p_nioacdb->io.close = (void *)io_comm_dev_close;
        p_nioacdb->io.read = (void *)io_comm_dev_read;
        p_nioacdb->io.stat = (void *)io_comm_dev_stat;
        p_nioacdb->io.seek = (void *)io_comm_dev_seek;
        p_nioacdb->io.notify = (void *)io_comm_dev_notify;
        p_nioacdb->io.write = (void *)io_comm_dev_write;
        p_nioacdb->st.st_mode = S_IFCHR | 0666;
        p_nioacdb->st.st_size = 1234;
        p_nioacdb->st.st_blocks = 1;
        p_nioacdb->st.st_ino = (int)p_nioacdb;
        p_nioacdb->st.st_mtime = p_nioacdb->st.st_atime = time(NULL);
    }
    LVM_TRACE(LVM_LOG_INFO, 358, "Invoking io_dir_add_file, path: %s, newfile at %p, rootdir at 0x%p\n", path, p_nioacdb,
              io_root);
    return io_dir_add_file(io_root, p_nioacdb, path);
}
