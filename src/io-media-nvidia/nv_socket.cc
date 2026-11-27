/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: socket=0x08045b88 close=0x08045e10 htonl=0x08045798 htons=0x08045c30 bind=0x08045120 connect=0x080459fc __get_errno_ptr=0x08045684 getpeername=0x08045a80 ntohs=0x080459a8 ntohl=0x080455b8 getsockname=0x08045258 listen=0x08045ce4 setsockopt=0x0804518c */
extern "C" {
int socket(int domain, int type, int protocol);
int close(int fd);
unsigned htonl(unsigned x);
unsigned short htons(unsigned short x);
unsigned ntohl(unsigned x);
unsigned short ntohs(unsigned short x);
int bind(int fd, const void *sa, int len);
int connect(int fd, const void *sa, int len);
int getpeername(int fd, void *sa, int *len);
int getsockname(int fd, void *sa, int *len);
int listen(int fd, int backlog);
int setsockopt(int fd, int level, int name, const void *v, int len);
int *__get_errno_ptr(void);
}

struct SockAddrIn {
    unsigned char len;
    unsigned char family;
    unsigned short port;
    unsigned addr;
    char zero[8];
};

struct NvSocket {
    void *vptr;
    int refs;
    int fd;
    SockAddrIn sa;
};

struct Linger {
    int onoff;
    int linger;
};

int nv_socket_create(NvSocket *s, int type, int domain, int proto) __asm__("FUN_0816dde0");
int nv_socket_create(NvSocket *s, int type, int domain, int proto)
{
    s->fd = socket(domain, type, proto);
    return s->fd == -1 ? 0x8000000a : 0;
}

int nv_socket_close(NvSocket *s) __asm__("FUN_0816de20");
int nv_socket_close(NvSocket *s)
{
    close(s->fd);
    s->fd = -1;
    return 0;
}

int nv_socket_get_handle(NvSocket *s, int *fd) __asm__("FUN_0816de40");
int nv_socket_get_handle(NvSocket *s, int *fd)
{
    *fd = s->fd;
    return 0;
}

int nv_socket_bind(NvSocket *s, unsigned short port, unsigned addr, int family) __asm__("FUN_0816de60");
int nv_socket_bind(NvSocket *s, unsigned short port, unsigned addr, int family)
{
    s->sa.addr = htonl(addr);
    s->sa.family = family;
    s->sa.port = htons(port);
    return bind(s->fd, &s->sa, 16) ? 0x8000000a : 0;
}

int nv_socket_connect(NvSocket *s, unsigned short port, unsigned addr, int family) __asm__("FUN_0816dec0");
int nv_socket_connect(NvSocket *s, unsigned short port, unsigned addr, int family)
{
    s->sa.addr = htonl(addr);
    s->sa.family = family;
    s->sa.port = htons(port);
    if (__builtin_expect(connect(s->fd, &s->sa, 16) != 0, 1)) {
        int e = *__get_errno_ptr();
        if (e == 256)
            return 0;
        if (e == 260)
            return 0x8000004f;
        return 0x8000000a;
    }
    return 0;
}

int nv_socket_get_peer(NvSocket *s, unsigned short *port, unsigned *addr, unsigned *family) __asm__("FUN_0816df60");
int nv_socket_get_peer(NvSocket *s, unsigned short *port, unsigned *addr, unsigned *family)
{
    SockAddrIn sa;
    int fd = s->fd;
    int len = 16;
    if (__builtin_expect(getpeername(fd, &sa, &len) != 0, 0))
        return 0x8000000a;
    *port = ntohs(sa.port);
    *addr = ntohl(sa.addr);
    *family = sa.family;
    return 0;
}

int nv_socket_get_name(NvSocket *s, unsigned short *port, unsigned *addr, unsigned *family) __asm__("FUN_0816dfe0");
int nv_socket_get_name(NvSocket *s, unsigned short *port, unsigned *addr, unsigned *family)
{
    SockAddrIn sa;
    int fd = s->fd;
    int len = 16;
    if (__builtin_expect(getsockname(fd, &sa, &len) != 0, 0))
        return 0x8000000a;
    *port = ntohs(sa.port);
    *addr = ntohl(sa.addr);
    *family = sa.family;
    return 0;
}

int nv_socket_listen(NvSocket *s, int backlog) __asm__("FUN_0816e060");
int nv_socket_listen(NvSocket *s, int backlog)
{
    return listen(s->fd, backlog) ? 0x8000000a : 0;
}

int nv_socket_set_broadcast(NvSocket *s, int v) __asm__("FUN_0816e080");
int nv_socket_set_broadcast(NvSocket *s, int v)
{
    int fd = s->fd;
    int val = v;
    return setsockopt(fd, 0xffff, 32, &val, 4) ? 0x8000000a : 0;
}

int nv_socket_set_debug(NvSocket *s, int v) __asm__("FUN_0816e0c0");
int nv_socket_set_debug(NvSocket *s, int v)
{
    int fd = s->fd;
    int val = v;
    return setsockopt(fd, 0xffff, 1, &val, 4) ? 0x8000000a : 0;
}

int nv_socket_unsupported(NvSocket *s, int v) __asm__("FUN_0816e100");
int nv_socket_unsupported(NvSocket *s, int v)
{
    return 0x8000000a;
}

int nv_socket_set_dontroute(NvSocket *s, int v) __asm__("FUN_0816e120");
int nv_socket_set_dontroute(NvSocket *s, int v)
{
    int fd = s->fd;
    int val = v;
    return setsockopt(fd, 0xffff, 16, &val, 4) ? 0x8000000a : 0;
}

int nv_socket_set_keepalive(NvSocket *s, int v) __asm__("FUN_0816e160");
int nv_socket_set_keepalive(NvSocket *s, int v)
{
    int fd = s->fd;
    int val = v;
    return setsockopt(fd, 0xffff, 8, &val, 4) ? 0x8000000a : 0;
}
