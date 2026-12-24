#include <dirent.h>
#include <errno.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "file_attr.h"
#include "inode_pool.h"
#include "mc_log.h"
#include "sbuff.h"

extern inode_pool_t *inode_pool __asm__("d_08060688");

file_attr_t *io_attr_calloc(void)
{
    file_attr_t *attr;

    attr = malloc(sizeof(*attr));
    if (attr != NULL) {
        attr->name = NULL;
        MC_DEBUG(2, 0x200, "io_attr_calloc, attr=%p\n", attr);
    } else {
        mc_print(0, "unable to allocate memory in io_attr_calloc()\n");
    }
    return attr;
}

int io_attr_init(file_attr_t *attr, const char *name, int mode)
{
    if (attr == NULL)
        return -1;
    if (name == NULL)
        return -1;
    if (attr->name != NULL)
        return -1;
    iofunc_attr_init(&attr->attr, mode, NULL, NULL);
    attr->name = strdup(name);
    if (attr->name == NULL) {
        mc_print(0, "unable to allocate memory in io_attr_init()\n");
        return -1;
    }
    attr->f5c = 0;
    attr->attr.inode = inode_pool_get(inode_pool);
    attr->attr.nlink = 1;
    attr->attr.mode = mode;
    attr->attr.uid = 0;
    attr->attr.gid = 0;
    attr->attr.mtime = 0;
    attr->attr.atime = 0;
    attr->attr.ctime = 0;
    attr->attr.rdev = 0;
    attr->buffer = NULL;
    attr->f6c = 0;
    attr->children = NULL;
    attr->next = NULL;
    attr->attr.nbytes = 0;
    return 0;
}

void resmgr_lists_init(file_conn_t *conn)
{
    pthread_mutex_init(&conn->mutex, NULL);
    conn->root = io_attr_calloc();
    if (conn->root == NULL) {
        mc_print(0, "isodd_resmgr_lists_init: can't init file attribute list, exiting..\n");
        exit(-1);
    }
    io_attr_init(conn->root, "/", S_IFDIR | 0777);
    conn->cwd = conn->root;
}

void io_attr_free(file_attr_t *attr)
{
    MC_DEBUG(2, 0x10000, "io_attr_free, attr=%p\n", attr);
    if (attr != NULL) {
        if (attr->name != NULL)
            free(attr->name);
        free(attr);
    }
}

int attr_list_lock(file_conn_t *conn)
{
    conn->cwd = conn->root;
    return pthread_mutex_lock(&conn->mutex);
}

int attr_list_unlock(file_conn_t *conn)
{
    conn->cwd = conn->root;
    return pthread_mutex_unlock(&conn->mutex);
}

int list_add_sub(file_conn_t *conn, file_attr_t *dir, file_attr_t *attr)
{
    if (attr == NULL)
        return -1;
    MC_DEBUG(2, 0x10000, "\tlist_add_sub:  %s\t, %p, %p,\t0x%08x,\t0x%x\n", attr->name, dir, attr, attr->attr.mode,
             (int)attr->attr.inode);
    if (dir == NULL) {
        if (conn->root != NULL) {
            mc_print(0, "current directory is NULL, but tree exist! exit..\n");
            exit(-1);
        }
        conn->root = attr;
        conn->cwd = attr;
    } else {
        attr->next = dir->children;
        dir->children = attr;
        if (attr->attr.mode & S_IFDIR)
            conn->cwd = attr;
        MC_DEBUG(2, 0x10000, "\tlist_add_sub: cwd is %s\t, %p,\t0x%08x,\t0x%x\n", conn->cwd->name, conn->cwd,
                 conn->cwd->attr.mode, (int)conn->cwd->attr.inode);
    }
    return 0;
}

int attr_list_remove(file_conn_t *conn, file_attr_t *attr)
{
    file_attr_t *prev = NULL;
    file_attr_t *p = conn->root;

    MC_DEBUG(2, 0x10000, "attr_list_remove:\n");
    while (p != NULL) {
        if (p == attr) {
            MC_DEBUG(2, 0x10000, "\t\t%d\t%d\t%s\n", 1, (int)attr->attr.inode, attr->name);
            if (prev != NULL)
                prev->next = p->next;
            else
                conn->root = p->next;
            break;
        }
        prev = p;
        p = p->next;
    }
    io_attr_free(attr);
    return 0;
}

int attr_list_count(file_attr_t *dir)
{
    file_attr_t *p;
    int n = 0;

    for (p = dir->children; p != NULL; p = p->next)
        n++;
    return n;
}

int attr_list_fsize(file_attr_t *attr, int *blocks)
{
    int size = -1;
    conn_t *conn = attr->conn;

    if (attr != NULL) {
        *blocks = 0;
        size = sbuff_list_channel_size((sbuff_list_t *)conn->buffers->in_mutex, attr->buffer, blocks);
        MC_DEBUG(2, 0x10000, "\t\tattr_list_fsize: %d blocks\n", *blocks);
    }
    return size;
}

file_attr_t *attr_list_find(file_conn_t *conn, const char *name, unsigned int *mode, int *err)
{
    file_attr_t *p = NULL;

    if (conn->cwd != NULL) {
        MC_DEBUG(2, 0x10000, "attr_list_find %s in\t%s,\t0x%08x\t%08o\t%d\n\t\t\tpos\tname\tp_attr\t\tmode\t\tinode\n", name,
                 conn->cwd->name, conn->cwd, conn->cwd->attr.mode, (int)conn->cwd->attr.inode);
        for (p = conn->cwd->children; p != NULL; p = p->next) {
            if (p->name != NULL)
                MC_DEBUG(2, 0x10000, "\t-\t%s\t0x%08x\t%04o\n", p->name, p, p->attr.mode);
            if (strcmp(p->name, name) == 0) {
                if ((p->attr.mode & *mode & S_IFMT) || *mode == 0x8000) {
                    MC_DEBUG(2, 0x10000, "\tFOUND!\t%06o\t%06o\n", p->attr.mode, *mode);
                    if (*mode == 0x8000 && (p->attr.mode & S_IFDIR))
                        *mode = p->attr.mode;
                    if (p->attr.mode & *mode & S_IFDIR) {
                        conn->cwd = p;
                        MC_DEBUG(2, 0x10000, "changed internal cwd to %s\n", p->name);
                    }
                    return p;
                } else {
                    if (p->attr.mode & S_IFDIR)
                        *err = EISDIR;
                    else
                        *err = ENOTDIR;
                    *mode = 0;
                    return p;
                }
                return p;
            }
        }
    }
    return p;
}

static inline int dirent_size(int len)
{
    int size = sizeof(struct dirent) + len;

    return size - len % 8 + 8;
}

int attr_list_read(file_attr_t *dir, char *buf, int *size, int count, long long *offset)
{
    int used = 0;
    int n = 0;
    struct dirent *d = NULL;
    int len;
    int left;
    file_attr_t *p = dir;

    if (dir != NULL && buf != NULL) {
        memset(buf, 0, *size);
        left = count - *offset;
        MC_DEBUG(2, 0x8000, "read in\t%s,\t%d\n\tpos\tname\tp_attr\t\tmode\t\tinode\n", dir->name, left);
        if (left > 0) {
            for (p = dir->children; p != NULL; p = p->next, n++) {
                if (n >= *offset) {
                    len = strlen(p->name);
                    if (*size - used < dirent_size(len))
                        break;
                    MC_DEBUG(2, 0x8000, "--- %s\tds %d, l %d, mod %d\n", p->name, sizeof(struct dirent), len, len % 8);
                    if (d == NULL)
                        d = (struct dirent *)buf;
                    else
                        d = (struct dirent *)((char *)d + d->d_reclen);
                    d->d_ino = p->attr.inode;
                    d->d_offset = n;
                    d->d_reclen = dirent_size(len);
                    d->d_namelen = len;
                    strcpy(d->d_name, p->name);
                    MC_DEBUG(2, 0x8000, "   p_d %08x, reclen %d, namelen %d\n", d, d->d_reclen, d->d_namelen);
                    used += d->d_reclen;
                    if (left <= n - *offset)
                        break;
                }
            }
            *offset = n;
            *size = used;
        } else {
            *size = 0;
        }
    }
    return *size;
}
