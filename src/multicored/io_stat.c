#include <errno.h>
#include <sys/param.h>
#include <pthread.h>
#include <string.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include "buffer_ocb.h"
#include "conn.h"
#include "file_attr.h"
#include "mc_log.h"

buffer_t *check_for_rdbuff(file_attr_t *attr, int create) __asm__("FUN_08052440");
int io_stat(resmgr_context_t *ctp, struct stat *msg, buffer_ocb_t *ocb) __asm__("FUN_08052900");

int io_stat(resmgr_context_t *ctp, struct stat *msg, buffer_ocb_t *ocb)
{
    file_attr_t *attr = ocb->attr;
    conn_t *conn = attr->conn;
    int blocks = 0;
    int size = 0;
    int have = 1;
    struct stat st;

    MC_DEBUG(3, 0x100, "  io_stat\t\"%s\"\t%08x, pid %d\n", attr->name, (int)attr->attr.inode, ctp->info.pid);
    st.st_ino = attr->attr.inode;
    if (ocb->attr->name[0] == '.' && ocb->attr->name[1] == '\0') {
        mc_print(0, "file '.'\n");
        return ENOSYS;
    }
    if (attr->attr.inode == conn->fc0)
        size = 1 - (int)ocb->offset;
    if (attr->attr.inode == conn->fbc)
        size = 2 - (int)ocb->offset;
    if (attr->attr.inode == conn->fc4)
        size = -1;
    if (attr->attr.inode == conn->fcc[0])
        size = -1;
    st.st_mode = attr->attr.mode;
    st.st_uid = attr->attr.uid;
    st.st_gid = attr->attr.gid;
    if (size == 0) {
        if (attr->attr.mode & 0x4000) {
            size = attr_list_count(attr) + 1;
        } else {
            pthread_mutex_lock(conn->buffers->in_mutex);
            if (ocb->f2c == NULL) {
                if (check_for_rdbuff(attr, 0) != NULL) {
                    ocb->f2c = ocb->attr->buffer;
                    while (pthread_mutex_trylock(&attr->buffer->mutex) != 0) {
                        delay(5);
                        continue;
                    }
                } else {
                    have = 0;
                }
            }
            if (have) {
                if (attr_list_lock((file_conn_t *)conn) != 0)
                    return EINVAL;
                size = attr_list_fsize(attr, &blocks);
                attr_list_unlock((file_conn_t *)conn);
                pthread_mutex_unlock(&attr->buffer->mutex);
            }
            pthread_mutex_unlock(conn->buffers->in_mutex);
        }
    }
    if (size > 0)
        st.st_size = size;
    else
        st.st_size = 0;
    st.st_size_hi = 0;
    st.st_blksize = 0x200;
    st.st_blocksize = 0x400;
    st.st_nblocks = blocks;
    st.st_blocks = 2;
    st.st_blocks_hi = 0;
    MC_DEBUG(3, 0x100, "\tio_stat\tsize %d\n\n", st.st_size);
    st.st_dev = 1;
    st.st_rdev = 1;
    st.st_ctime = st.st_atime = st.st_mtime = time(NULL);
    st.st_nlink = 1;
    *msg = st;
    SETIOV(ctp->iov, msg, sizeof(st));
    return _RESMGR_NPARTS(1);
}
