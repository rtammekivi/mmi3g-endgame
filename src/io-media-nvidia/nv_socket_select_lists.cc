/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -fno-if-conversion */
/* asmtree-syms: select=0x080453b4 */
#include <vector>
#include <algorithm>
#include <sys/select.h>
#include <sys/time.h>

struct NvSocket;

struct NvSelectEntry {
    int fd;
    int ready;
};

typedef std::vector<NvSelectEntry> NvSelectList;

int nv_socket_select(NvSocket *s, NvSelectList *r, NvSelectList *w, NvSelectList *x, unsigned ms) __asm__("FUN_0816efc0");
int nv_socket_select(NvSocket *s, NvSelectList *r, NvSelectList *w, NvSelectList *x, unsigned ms)
{
    fd_set rs, ws, xs;
    struct timeval tv;
    int maxfd = 0;
    NvSelectList::iterator it;

    tv.tv_sec = ms / 1000;
    tv.tv_usec = (ms % 1000) * 1000;
    FD_ZERO(&rs);
    FD_ZERO(&xs);
    FD_ZERO(&ws);
    for (it = r->begin(); it != r->end(); ++it) {
        int fd = it->fd;
        FD_SET(fd, &rs);
        int t = fd;
        maxfd = std::max(t, maxfd);
    }
    for (it = w->begin(); it != w->end(); ++it) {
        int fd = it->fd;
        FD_SET(fd, &ws);
        int t = fd;
        maxfd = std::max(t, maxfd);
    }
    for (it = x->begin(); it != x->end(); ++it) {
        int fd = it->fd;
        FD_SET(fd, &xs);
        int t = fd;
        maxfd = std::max(t, maxfd);
    }
    if (select(maxfd + 1, &rs, &ws, &xs, &tv) == -1)
        return 0x8000000a;
    for (it = r->begin(); it != r->end(); ++it)
        it->ready = FD_ISSET(it->fd, &rs) != 0;
    for (it = w->begin(); it != w->end(); ++it)
        it->ready = FD_ISSET(it->fd, &ws) != 0;
    for (it = x->begin(); it != x->end(); ++it)
        it->ready = FD_ISSET(it->fd, &xs) != 0;
    return 0;
}
