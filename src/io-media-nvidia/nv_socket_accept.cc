/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: socket=0x08045b88 close=0x08045e10 htonl=0x08045798 htons=0x08045c30 bind=0x08045120 connect=0x080459fc __get_errno_ptr=0x08045684 getpeername=0x08045a80 ntohs=0x080459a8 ntohl=0x080455b8 getsockname=0x08045258 listen=0x08045ce4 setsockopt=0x0804518c getsockopt=0x08045204 recv=0x080458dc recvfrom=0x08045918 send=0x08045abc sendto=0x080456a8 fcntl=0x08045db0 gethostname=0x08045ae0 gethostbyname=0x08045be8 strcpy=0x08044fb8 memcpy=0x0804524c inet_ntoa=0x08045a20 accept=0x0804578c select=0x080453b4 _Znwj=0x08045c60 */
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
int accept(int fd, void *sa, int *len);
struct timeval {
    long tv_sec;
    long tv_usec;
};
typedef struct fd_set {
    int fds_bits[8];
} fd_set;
int select(int n, fd_set *r, fd_set *w, fd_set *e, struct timeval *tv);
void *_Znwj(unsigned n);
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


void nv_socket_ctor(NvSocket *p) __asm__("FUN_0816d9e0");

void *nv_socket_accept(NvSocket *s, unsigned *addr) __asm__("FUN_0816ece0");
void *nv_socket_accept(NvSocket *s, unsigned *addr)
{
    int sfd = s->fd;
    int len = 16;
    SockAddrIn sa = { 0 };
    int fd = accept(sfd, &sa, &len);
    if (fd == -1)
        return 0;
    NvSocket *p = (NvSocket *)_Znwj(32);
    nv_socket_ctor(p);
    ((int (**)(NvSocket *, int))p->vptr)[31](p, fd);
    *addr = ntohl(sa.addr);
    return (char *)p + *(int *)((char *)p->vptr - 28);
}

int nv_socket_wait_read(NvSocket *s, unsigned ms) __asm__("FUN_0816ed80");
int nv_socket_wait_read(NvSocket *s, unsigned ms)
{
    int hr = 0x8000000a;
    struct timeval tv;
    fd_set set;
    tv.tv_sec = ms / 1000;
    tv.tv_usec = (ms % 1000) * 1000;
    __builtin_memset(&set, 0, sizeof(set));
    set.fds_bits[(unsigned)s->fd / 32] |= 1 << ((unsigned)s->fd % 32);
    if (select(s->fd + 1, &set, 0, 0, &tv) == -1)
        return hr;
    if ((set.fds_bits[(unsigned)s->fd / 32] & (1 << ((unsigned)s->fd % 32))))
        hr = 0;
    return hr;
}

int nv_socket_wait_write(NvSocket *s, unsigned ms) __asm__("FUN_0816ee40");
int nv_socket_wait_write(NvSocket *s, unsigned ms)
{
    int hr = 0x8000000a;
    struct timeval tv;
    fd_set set;
    tv.tv_sec = ms / 1000;
    tv.tv_usec = (ms % 1000) * 1000;
    __builtin_memset(&set, 0, sizeof(set));
    set.fds_bits[(unsigned)s->fd / 32] |= 1 << ((unsigned)s->fd % 32);
    if (select(s->fd + 1, 0, &set, 0, &tv) == -1)
        return hr;
    if ((set.fds_bits[(unsigned)s->fd / 32] & (1 << ((unsigned)s->fd % 32))))
        hr = 0;
    return hr;
}

int nv_socket_wait_except(NvSocket *s, unsigned ms) __asm__("FUN_0816ef00");
int nv_socket_wait_except(NvSocket *s, unsigned ms)
{
    int hr = 0x8000000a;
    struct timeval tv;
    fd_set set;
    tv.tv_sec = ms / 1000;
    tv.tv_usec = (ms % 1000) * 1000;
    __builtin_memset(&set, 0, sizeof(set));
    set.fds_bits[(unsigned)s->fd / 32] |= 1 << ((unsigned)s->fd % 32);
    if (select(s->fd + 1, 0, 0, &set, &tv) == -1)
        return hr;
    if ((set.fds_bits[(unsigned)s->fd / 32] & (1 << ((unsigned)s->fd % 32))))
        hr = 0;
    return hr;
}
