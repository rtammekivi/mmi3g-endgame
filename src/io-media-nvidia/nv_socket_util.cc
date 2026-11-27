/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: socket=0x08045b88 close=0x08045e10 htonl=0x08045798 htons=0x08045c30 bind=0x08045120 connect=0x080459fc __get_errno_ptr=0x08045684 getpeername=0x08045a80 ntohs=0x080459a8 ntohl=0x080455b8 getsockname=0x08045258 listen=0x08045ce4 setsockopt=0x0804518c getsockopt=0x08045204 recv=0x080458dc recvfrom=0x08045918 send=0x08045abc sendto=0x080456a8 fcntl=0x08045db0 gethostname=0x08045ae0 gethostbyname=0x08045be8 strcpy=0x08044fb8 memcpy=0x0804524c inet_ntoa=0x08045a20 inet_addr=0x080455ac ioctl=0x08045018 */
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
int getsockopt(int fd, int level, int name, void *v, int *len);
int recv(int fd, void *buf, unsigned n, int flags);
int recvfrom(int fd, void *buf, unsigned n, int flags, void *sa, int *len);
int send(int fd, const void *buf, unsigned n, int flags);
int sendto(int fd, const void *buf, unsigned n, int flags, const void *sa, int len);
int fcntl(int fd, int cmd, ...);
int gethostname(char *name, unsigned len);
struct hostent {
    char *h_name;
    char **h_aliases;
    int h_addrtype;
    int h_length;
    char **h_addr_list;
};
struct hostent *gethostbyname(const char *name);
char *strcpy(char *d, const char *s);
void *memcpy(void *d, const void *s, unsigned n);
struct in_addr {
    unsigned s_addr;
} __attribute__((__packed__));
char *inet_ntoa(struct in_addr a);
unsigned inet_addr(const char *s);
int ioctl(int fd, int cmd, ...);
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

int nv_socket_inet_addr(unsigned *out, const char *str) __asm__("FUN_0816e8c0");
int nv_socket_inet_addr(unsigned *out, const char *str)
{
    *out = ntohl(inet_addr(str));
    return 0;
}

int nv_socket_inet_ntoa(char *out, unsigned addr) __asm__("FUN_0816e900");
int nv_socket_inet_ntoa(char *out, unsigned addr)
{
    struct in_addr a;
    a.s_addr = htonl(addr);
    char *p = inet_ntoa(a);
    if (!p)
        return 0x8000000a;
    strcpy(out, p);
    return 0;
}

int nv_socket_get_accept_conn(NvSocket *s) __asm__("FUN_0816e960");
int nv_socket_get_accept_conn(NvSocket *s)
{
    int fd = s->fd;
    int v = 0;
    int len = 4;
    if (getsockopt(fd, 0xffff, 2, &v, &len))
        return 0;
    return v != 0;
}

int nv_socket_get_broadcast(NvSocket *s) __asm__("FUN_0816e9a0");
int nv_socket_get_broadcast(NvSocket *s)
{
    int fd = s->fd;
    int v = 0;
    int len = 4;
    if (getsockopt(fd, 0xffff, 32, &v, &len))
        return 0;
    return v != 0;
}

int nv_socket_get_debug(NvSocket *s) __asm__("FUN_0816e9e0");
int nv_socket_get_debug(NvSocket *s)
{
    int fd = s->fd;
    int v = 0;
    int len = 4;
    if (getsockopt(fd, 0xffff, 1, &v, &len))
        return 0;
    return v != 0;
}

int nv_socket_get_unsupported(NvSocket *s) __asm__("FUN_0816ea20");
int nv_socket_get_unsupported(NvSocket *s)
{
    return 0;
}

int nv_socket_get_dontroute(NvSocket *s) __asm__("FUN_0816ea40");
int nv_socket_get_dontroute(NvSocket *s)
{
    int fd = s->fd;
    int v = 0;
    int len = 4;
    if (getsockopt(fd, 0xffff, 16, &v, &len))
        return 0;
    return v != 0;
}

int nv_socket_get_error(NvSocket *s) __asm__("FUN_0816ea80");
int nv_socket_get_error(NvSocket *s)
{
    int fd = s->fd;
    int v = 0;
    int len = 4;
    if (getsockopt(fd, 0xffff, 0x1007, &v, &len))
        return 0;
    return v != 0;
}

int nv_socket_get_keepalive(NvSocket *s) __asm__("FUN_0816eae0");
int nv_socket_get_keepalive(NvSocket *s)
{
    int fd = s->fd;
    int v = 0;
    int len = 4;
    if (getsockopt(fd, 0xffff, 8, &v, &len))
        return 0;
    return v != 0;
}

int nv_socket_get_rcvbuf(NvSocket *s) __asm__("FUN_0816eb20");
int nv_socket_get_rcvbuf(NvSocket *s)
{
    int fd = s->fd;
    int v = 0;
    int len = 4;
    if (getsockopt(fd, 0xffff, 0x2003, &v, &len))
        return 0;
    return v;
}

int nv_socket_get_reuseaddr(NvSocket *s) __asm__("FUN_0816eb60");
int nv_socket_get_reuseaddr(NvSocket *s)
{
    int fd = s->fd;
    int v = 0;
    int len = 4;
    if (getsockopt(fd, 0xffff, 4, &v, &len))
        return 0;
    return v != 0;
}

int nv_socket_get_type(NvSocket *s) __asm__("FUN_0816eba0");
int nv_socket_get_type(NvSocket *s)
{
    int fd = s->fd;
    int v = 0;
    int len = 4;
    if (getsockopt(fd, 0xffff, 0x1008, &v, &len))
        return 0;
    return v;
}

unsigned nv_socket_htonl(NvSocket *s, unsigned x) __asm__("FUN_0816ebe0");
unsigned nv_socket_htonl(NvSocket *s, unsigned x)
{
    return htonl(x);
}

unsigned short nv_socket_htons(NvSocket *s, unsigned short x) __asm__("FUN_0816ec00");
unsigned short nv_socket_htons(NvSocket *s, unsigned short x)
{
    return htons(x);
}

unsigned nv_socket_ntohl(NvSocket *s, unsigned x) __asm__("FUN_0816ec20");
unsigned nv_socket_ntohl(NvSocket *s, unsigned x)
{
    return ntohl(x);
}

unsigned short nv_socket_ntohs(NvSocket *s, unsigned short x) __asm__("FUN_0816ec40");
unsigned short nv_socket_ntohs(NvSocket *s, unsigned short x)
{
    return ntohs(x);
}

int nv_socket_bytes_available(NvSocket *s) __asm__("FUN_0816ec60");
int nv_socket_bytes_available(NvSocket *s)
{
    int n;
    if (ioctl(s->fd, 0x4004667f, &n))
        return 0;
    return n;
}

int nv_socket_set_handle(NvSocket *s, int fd) __asm__("FUN_0816eca0");
int nv_socket_set_handle(NvSocket *s, int fd)
{
    s->fd = fd;
    return 0;
}

int nv_socket_detach(NvSocket *s) __asm__("FUN_0816ecc0");
int nv_socket_detach(NvSocket *s)
{
    s->fd = -1;
    return 0;
}
