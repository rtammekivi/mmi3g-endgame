/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: socket=0x08045b88 close=0x08045e10 htonl=0x08045798 htons=0x08045c30 bind=0x08045120 connect=0x080459fc __get_errno_ptr=0x08045684 getpeername=0x08045a80 ntohs=0x080459a8 ntohl=0x080455b8 getsockname=0x08045258 listen=0x08045ce4 setsockopt=0x0804518c getsockopt=0x08045204 recv=0x080458dc recvfrom=0x08045918 send=0x08045abc sendto=0x080456a8 fcntl=0x08045db0 gethostname=0x08045ae0 gethostbyname=0x08045be8 strcpy=0x08044fb8 memcpy=0x0804524c inet_ntoa=0x08045a20 */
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
};
char *inet_ntoa(struct in_addr a);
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

int nv_socket_set_oobinline(NvSocket *s, int v) __asm__("FUN_0816e1e0");
int nv_socket_set_oobinline(NvSocket *s, int v)
{
    int fd = s->fd;
    int val = v;
    return setsockopt(fd, 0xffff, 0x100, &val, 4) ? 0x8000000a : 0;
}

int nv_socket_set_reuseaddr(NvSocket *s, int v) __asm__("FUN_0816e220");
int nv_socket_set_reuseaddr(NvSocket *s, int v)
{
    int fd = s->fd;
    int val = v;
    return setsockopt(fd, 0xffff, 4, &val, 4) ? 0x8000000a : 0;
}

struct IpMreq {
    unsigned group;
    unsigned iface;
};

int nv_socket_add_membership(NvSocket *s, unsigned group, unsigned iface) __asm__("FUN_0816e260");
int nv_socket_add_membership(NvSocket *s, unsigned group, unsigned iface)
{
    IpMreq m;
    m.group = htonl(group);
    m.iface = htonl(iface);
    return setsockopt(s->fd, 0, 12, &m, 8) ? 0x8000000a : 0;
}

int nv_socket_drop_membership(NvSocket *s, unsigned group, unsigned iface) __asm__("FUN_0816e2c0");
int nv_socket_drop_membership(NvSocket *s, unsigned group, unsigned iface)
{
    IpMreq m;
    m.group = htonl(group);
    m.iface = htonl(iface);
    return setsockopt(s->fd, 0, 13, &m, 8) ? 0x8000000a : 0;
}

int nv_socket_set_multicast_ttl(NvSocket *s, int v) __asm__("FUN_0816e320");
int nv_socket_set_multicast_ttl(NvSocket *s, int v)
{
    return setsockopt(s->fd, 0, 10, &v, 4) ? 0x8000000a : 0;
}

int nv_socket_set_multicast_if(NvSocket *s, unsigned short v) __asm__("FUN_0816e360");
int nv_socket_set_multicast_if(NvSocket *s, unsigned short v)
{
    int val = htons(v);
    return setsockopt(s->fd, 0, 9, &val, 4) ? 0x8000000a : 0;
}

int nv_socket_get_linger(NvSocket *s, unsigned short *on, unsigned short *t) __asm__("FUN_0816e3c0");
int nv_socket_get_linger(NvSocket *s, unsigned short *on, unsigned short *t)
{
    Linger l;
    int fd = s->fd;
    int len = 8;
    if (__builtin_expect(getsockopt(fd, 0xffff, 0x80, &l, &len) != 0, 0))
        return 0x8000000a;
    *on = l.onoff;
    *t = l.linger;
    return 0;
}
