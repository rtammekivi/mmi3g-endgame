#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <errno.h>
#include <time.h>
#include <sys/iomsg.h>
#include "lvm.h"

typedef struct io_hello {
    io_obj_t io;
    unsigned pos;
    int f20;
    struct stat st;
    io_trigger_t notify;
} io_hello_t;

extern char io_hello_text[16] __asm__("d_0806c710");

io_obj_t *io_hello_dev_open(io_hello_t *p_iohello, int oflag) __asm__("FUN_08043d60");
int io_hello_dev_close(io_hello_t *p_iohello) __asm__("FUN_08043e80");
int io_hello_dev_seek(io_hello_t *p_iohello, int op, long long *pos) __asm__("FUN_08043ea0");
int io_hello_dev_read(io_hello_t *p_iohello, void *buf, int nbytes) __asm__("FUN_08043f20");
int io_hello_dev_notify(io_hello_t *p_iohello, io_trigger_t *notify) __asm__("FUN_08044020");
int io_hello_dev_stat(io_hello_t *p_iohello, struct stat *p_stat) __asm__("FUN_08044060");
int io_hello_dev_add(const char *path) __asm__("FUN_08044100");

io_obj_t *io_hello_dev_open(io_hello_t *p_iohello, int oflag)
{
    io_hello_t *p_niohello = calloc(sizeof(*p_niohello), 1);

    LVM_TRACE(1, 33, "iotrc: called (p_iohello @ 0x%p, p_niohello @ 0x%p)\n", p_iohello, p_niohello);
    LVM_TRACE(1, 34, "iotrc: stat @ 0x%p\n", p_iohello->io.stat);
    memcpy(p_niohello, p_iohello, sizeof(*p_niohello));
    LVM_TRACE(1, 41, "iotrc: stat @ 0x%p, %d, %d\n", p_niohello->io.stat, offsetof(io_obj_t, stat), offsetof(io_hello_t, io.stat));
    return &p_niohello->io;
}

int io_hello_dev_close(io_hello_t *p_iohello)
{
    free(p_iohello);
    return 0;
}

int io_hello_dev_seek(io_hello_t *p_iohello, int op, long long *pos)
{
    int ret = 0;

    switch (op) {
    case 1:
        p_iohello->pos = *pos;
        break;
    case 2:
        *pos = (int)p_iohello->pos;
        break;
    case 3:
        *pos = p_iohello->st.st_size;
        break;
    default:
        ret = -1;
        break;
    }
    return ret;
}

int io_hello_dev_read(io_hello_t *p_iohello, void *buf, int nbytes)
{
    unsigned toread;

    strcpy(buf, io_hello_text);
    if (p_iohello->pos < sizeof(io_hello_text)) {
        toread = p_iohello->pos + nbytes;
        if (toread > sizeof(io_hello_text))
            toread = sizeof(io_hello_text) - p_iohello->pos;
        LVM_TRACE(3, 94, "file pointer: %d, toread: %d\n", p_iohello->pos, toread);
        memcpy(buf, io_hello_text + p_iohello->pos, toread);
        p_iohello->pos += toread;
        return toread;
    }
    errno = -1;
    return -1;
}

int io_hello_dev_notify(io_hello_t *p_iohello, io_trigger_t *notify)
{
    memcpy(&p_iohello->notify, notify, sizeof(*notify));
    return p_iohello->pos < sizeof(io_hello_text) ? _NOTIFY_COND_INPUT : _NOTIFY_COND_OBAND;
}

int io_hello_dev_stat(io_hello_t *p_iohello, struct stat *p_stat)
{
    LVM_TRACE(1, 134, "iotrc: dir_stat called, p_iohello = 0x%p, p_stat = 0x%p!\n", p_iohello, p_stat);
    memcpy(p_stat, &p_iohello->st, sizeof(*p_stat));
    return 0;
}

int io_hello_dev_add(const char *path)
{
    io_hello_t *p_iohello = calloc(sizeof(*p_iohello), 1);

    if (!LVM_BADPTR(p_iohello)) {
        p_iohello->io.open = (void *)io_hello_dev_open;
        p_iohello->io.close = (void *)io_hello_dev_close;
        p_iohello->io.read = (void *)io_hello_dev_read;
        p_iohello->io.stat = (void *)io_hello_dev_stat;
        p_iohello->io.seek = (void *)io_hello_dev_seek;
        p_iohello->st.st_mode = S_IFCHR | 0666;
        p_iohello->st.st_size = strlen(io_hello_text);
        p_iohello->st.st_blocks = 1;
        p_iohello->st.st_ino = (int)p_iohello;
        p_iohello->st.st_mtime = p_iohello->st.st_atime = time(NULL);
    }
    LVM_TRACE(5, 164, "Invoking io_dir_add_file, path: %s, newfile at %p, rootdir at 0x%p\n", path, p_iohello, io_root);
    return io_dir_add_file(io_root, p_iohello, path);
}
