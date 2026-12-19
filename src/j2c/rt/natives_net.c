#include "gen.h"
#include "rt.h"

#ifdef J2C_HAS_java_net_InetAddress
#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <netinet/in.h>
#ifdef __QNXNTO__
#define TCP_NODELAY 1
#else
#include <netinet/tcp.h>
#endif
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#define FD(o) (((S_java_io_FileDescriptor *)(o))->f_descriptor)
#define INET(o) ((S_java_net_InetAddress *)(o))

static pthread_mutex_t resolver = PTHREAD_MUTEX_INITIALIZER;

static void throw_socket(J2cThread *t, int err)
{
#ifdef J2C_HAS_java_net_SocketException
    J2cClass *c = &K_java_net_SocketException;
#ifdef J2C_HAS_java_net_ConnectException
    if (err == ECONNREFUSED) c = &K_java_net_ConnectException;
#endif
#ifdef J2C_HAS_java_net_BindException
    if (err == EADDRINUSE || err == EADDRNOTAVAIL) c = &K_java_net_BindException;
#endif
#ifdef J2C_HAS_java_net_NoRouteToHostException
    if (err == EHOSTUNREACH || err == ENETUNREACH) c = &K_java_net_NoRouteToHostException;
#endif
    j2c_throw_msg(t, c, strerror(err));
#else
    j2c_throw_io(t, strerror(err));
#endif
}

static void throw_unknown_host(J2cThread *t, const char *host)
{
#ifdef J2C_HAS_java_net_UnknownHostException
    j2c_throw_msg(t, &K_java_net_UnknownHostException, host);
#else
    j2c_throw_io(t, host);
#endif
}

static void throw_timeout(J2cThread *t, const char *msg)
{
#ifdef J2C_HAS_java_io_InterruptedIOException
    j2c_throw_msg(t, &K_java_io_InterruptedIOException, msg);
#else
    j2c_throw_io(t, msg);
#endif
}

static int fd_of(J2cThread *t, jobj fd)
{
    if (!fd || FD(fd) == -1) {
        throw_socket(t, EBADF);
        return -1;
    }
    return (int)FD(fd);
}

static jint addr_int(jobj a)
{
    const unsigned char *b;
    if (!a || !INET(a)->f_ipaddress || J2C_ALEN(INET(a)->f_ipaddress) < 4) return 0;
    b = J2C_ADATA(INET(a)->f_ipaddress);
    return (jint)((unsigned)b[0] << 24 | b[1] << 16 | b[2] << 8 | b[3]);
}

static void sockaddr_of(struct sockaddr_in *sa, jobj a, int port)
{
    memset(sa, 0, sizeof *sa);
    sa->sin_family = AF_INET;
    sa->sin_port = htons((unsigned short)port);
    sa->sin_addr.s_addr = htonl((uint32_t)addr_int(a));
}

static jobj new_inet(J2cThread *t, uint32_t host_order, const char *name)
{
    jobj o, b;
    unsigned char *p;
    j2c_init_class(t, &K_java_net_InetAddress);
    if (t->exc) return 0;
    b = j2c_newarray(t, &j2c_prim_B, 4);
    if (!b) return 0;
    t->keep[2] = b;
    o = j2c_new(t, &K_java_net_InetAddress);
    t->keep[2] = 0;
    if (!o) return 0;
    p = J2C_ADATA(b);
    p[0] = host_order >> 24;
    p[1] = host_order >> 16;
    p[2] = host_order >> 8;
    p[3] = host_order;
    INET(o)->f_ipaddress = b;
    INET(o)->f_family = 2;
    if (name) {
        jobj s;
        t->keep[2] = o;
        s = j2c_string_utf8(t, name);
        t->keep[2] = 0;
        if (!s) return 0;
        INET(o)->f_hostName = s;
    }
    return o;
}

static char *cstr(jobj s)
{
    S_java_lang_String *str = (S_java_lang_String *)s;
    const jchar *u = (const jchar *)J2C_ADATA(str->f_value) + str->f_offset;
    jint n = str->f_count, i;
    char *b = malloc(n + 1);
    if (!b) return 0;
    for (i = 0; i < n; i++) b[i] = u[i] < 0x80 ? (char)u[i] : '?';
    b[n] = 0;
    return b;
}

static int wait_readable(J2cThread *t, int fd, int ms)
{
    fd_set r;
    struct timeval tv;
    int n;
    if (ms <= 0 || fd >= FD_SETSIZE) return 1;
    do {
        FD_ZERO(&r);
        FD_SET(fd, &r);
        tv.tv_sec = ms / 1000;
        tv.tv_usec = (ms % 1000) * 1000;
        j2c_enter_native(t);
        n = select(fd + 1, &r, 0, 0, &tv);
        j2c_leave_native(t);
    } while (n < 0 && errno == EINTR);
    if (n < 0) {
        throw_socket(t, errno);
        return 0;
    }
    if (n == 0) {
        throw_timeout(t, "timed out");
        return 0;
    }
    return 1;
}

static jobj box_int(J2cThread *t, J2cClass *c, jint v)
{
    jobj o;
    j2c_init_class(t, c);
    if (t->exc) return 0;
    o = j2c_new(t, c);
    if (!o) return 0;
    if (c == &K_java_lang_Boolean) ((S_java_lang_Boolean *)o)->f_value = v != 0;
    else if (c == &K_java_lang_Byte) ((S_java_lang_Byte *)o)->f_value = (jbyte)v;
    else ((S_java_lang_Integer *)o)->f_value = v;
    return o;
}

static int unbox_int(jobj o, jint *v)
{
    if (!o) return 0;
    if (o->cls == &K_java_lang_Boolean) *v = ((S_java_lang_Boolean *)o)->f_value;
    else if (o->cls == &K_java_lang_Byte) *v = ((S_java_lang_Byte *)o)->f_value;
    else if (o->cls == &K_java_lang_Integer) *v = ((S_java_lang_Integer *)o)->f_value;
    else return 0;
    return 1;
}

void M_java_net_InetAddress__oneTimeInitialization__Z_4V(J2cThread *t, jint v)
{
    (void)t;
    (void)v;
    signal(SIGPIPE, SIG_IGN);
}

static jobj resolve(J2cThread *t, jobj name, int all)
{
    char *h = cstr(name);
    struct hostent *he;
    uint32_t addrs[16];
    int n = 0, i;
    jobj a;
    if (!h) return 0;
    j2c_enter_native(t);
    pthread_mutex_lock(&resolver);
    he = gethostbyname(h);
    if (he && he->h_addrtype == AF_INET)
        for (; he->h_addr_list[n] && n < 16; n++) {
            uint32_t x;
            memcpy(&x, he->h_addr_list[n], 4);
            addrs[n] = ntohl(x);
        }
    pthread_mutex_unlock(&resolver);
    j2c_leave_native(t);
    if (!n) {
        throw_unknown_host(t, h);
        free(h);
        return 0;
    }
    if (!all) {
        a = new_inet(t, addrs[0], h);
        free(h);
        return a;
    }
    a = j2c_newarray(t, &K_java_net_InetAddress, n);
    if (a) {
        t->keep[1] = a;
        for (i = 0; i < n; i++) {
            jobj x = new_inet(t, addrs[i], h);
            if (!x) break;
            J2C_AELEM(a, jobj, i) = x;
        }
        t->keep[1] = 0;
    }
    free(h);
    return t->exc ? 0 : a;
}

jobj M_java_net_InetAddress__getAliasesByNameImpl__Ljava_lang_String_2_4_3Ljava_net_InetAddress_2(J2cThread *t, jobj name)
{
    return resolve(t, name, 1);
}

jobj M_java_net_InetAddress__getHostByNameImpl__Ljava_lang_String_2Z_4Ljava_net_InetAddress_2(J2cThread *t, jobj name,
                                                                                            jint v6)
{
    (void)v6;
    return resolve(t, name, 0);
}

jobj M_java_net_InetAddress__getHostByAddrImpl___3B_4Ljava_net_InetAddress_2(J2cThread *t, jobj b)
{
    const unsigned char *p = J2C_ADATA(b);
    uint32_t a = (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3], n = htonl(a);
    struct hostent *he;
    char name[256] = "";
    j2c_enter_native(t);
    pthread_mutex_lock(&resolver);
    he = gethostbyaddr((const char *)&n, 4, AF_INET);
    if (he && he->h_name) {
        strncpy(name, he->h_name, sizeof name - 1);
    }
    pthread_mutex_unlock(&resolver);
    j2c_leave_native(t);
    if (!name[0]) {
        throw_unknown_host(t, 0);
        return 0;
    }
    return new_inet(t, a, name);
}

jobj M_java_net_InetAddress__getHostNameImpl___4Ljava_lang_String_2(J2cThread *t)
{
    char name[256];
    if (gethostname(name, sizeof name)) strcpy(name, "localhost");
    name[sizeof name - 1] = 0;
    return j2c_string_utf8(t, name);
}

jint M_java_net_InetAddress__inetAddrImpl__Ljava_lang_String_2_4I(J2cThread *t, jobj s)
{
    char *h = cstr(s);
    struct in_addr a;
    jint r = 0;
    if (!h) return 0;
    if (inet_aton(h, &a)) r = (jint)ntohl(a.s_addr);
    else throw_unknown_host(t, h);
    free(h);
    return r;
}

jobj M_java_net_InetAddress__inetNtoaImpl__I_4Ljava_lang_String_2(J2cThread *t, jint a)
{
    char b[16];
    uint32_t u = (uint32_t)a;
    snprintf(b, sizeof b, "%u.%u.%u.%u", u >> 24, (u >> 16) & 255, (u >> 8) & 255, u & 255);
    return j2c_string_utf8(t, b);
}

static void create(J2cThread *t, jobj fd, int type)
{
    int s = socket(AF_INET, type, 0);
    if (s < 0) {
        throw_socket(t, errno);
        return;
    }
    FD(fd) = s;
}

void M_java_net_Socket__oneTimeInitialization__Z_4V(J2cThread *t, jint v)
{
    (void)t;
    (void)v;
    signal(SIGPIPE, SIG_IGN);
}

void M_java_net_SocketImpl__oneTimeInitialization__Z_4V(J2cThread *t, jint v)
{
    (void)t;
    (void)v;
}

jint M_java_net_Socket__getSocketFlags___4I(J2cThread *t)
{
    (void)t;
    return 0;
}

#ifdef J2C_HAS_com_ibm_oti_connection_socket_Socket
jint M_com_ibm_oti_connection_socket_Socket__getSocketFlags___4I(J2cThread *t)
{
    (void)t;
    return 0;
}
#endif

void M_java_net_SocketImpl__createStreamSocketImpl__Ljava_io_FileDescriptor_2Z_4V(J2cThread *t, jobj fd, jint v4)
{
    (void)v4;
    create(t, fd, SOCK_STREAM);
}

void M_java_net_SocketImpl__createDatagramSocketImpl__Ljava_io_FileDescriptor_2Z_4V(J2cThread *t, jobj fd, jint v4)
{
    (void)v4;
    create(t, fd, SOCK_DGRAM);
}

void M_java_net_Socket__socketCloseImpl__Ljava_io_FileDescriptor_2_4V(J2cThread *t, jobj fd)
{
    int s = fd ? (int)FD(fd) : -1;
    if (s == -1) return;
    FD(fd) = -1;
    j2c_enter_native(t);
    close(s);
    j2c_leave_native(t);
}

jobj M_java_net_Socket__getSocketLocalAddressImpl__Ljava_io_FileDescriptor_2Z_4Ljava_net_InetAddress_2(J2cThread *t, jobj fd,
                                                                                                     jint v6)
{
    struct sockaddr_in sa;
    socklen_t n = sizeof sa;
    (void)v6;
    if (FD(fd) == -1 || getsockname((int)FD(fd), (struct sockaddr *)&sa, &n)) return new_inet(t, 0, 0);
    return new_inet(t, ntohl(sa.sin_addr.s_addr), 0);
}

jint M_java_net_Socket__getSocketLocalPortImpl__Ljava_io_FileDescriptor_2Z_4I(J2cThread *t, jobj fd, jint v6)
{
    struct sockaddr_in sa;
    socklen_t n = sizeof sa;
    (void)t;
    (void)v6;
    if (FD(fd) == -1 || getsockname((int)FD(fd), (struct sockaddr *)&sa, &n)) return 0;
    return ntohs(sa.sin_port);
}

static int sockopt(int opt, int *level, int *name)
{
    switch (opt) {
    case 1: *level = IPPROTO_TCP; *name = TCP_NODELAY; return 'Z';
    case 3: *level = IPPROTO_IP; *name = IP_TOS; return 'I';
    case 4: *level = SOL_SOCKET; *name = SO_REUSEADDR; return 'Z';
    case 8: *level = SOL_SOCKET; *name = SO_KEEPALIVE; return 'Z';
    case 32: *level = SOL_SOCKET; *name = SO_BROADCAST; return 'Z';
    case 4097: *level = SOL_SOCKET; *name = SO_SNDBUF; return 'I';
    case 4098: *level = SOL_SOCKET; *name = SO_RCVBUF; return 'I';
    case 4099: *level = SOL_SOCKET; *name = SO_OOBINLINE; return 'Z';
    case 17: *level = IPPROTO_IP; *name = IP_MULTICAST_TTL; return 'B';
    }
    return 0;
}

jobj M_java_net_Socket__getSocketOptionImpl__Ljava_io_FileDescriptor_2I_4Ljava_lang_Object_2(J2cThread *t, jobj fd, jint opt)
{
    int s = fd_of(t, fd), level, name, kind;
    if (s < 0) return 0;
    if (opt == 128) {
        struct linger l;
        socklen_t n = sizeof l;
        if (getsockopt(s, SOL_SOCKET, SO_LINGER, &l, &n)) {
            throw_socket(t, errno);
            return 0;
        }
        return box_int(t, &K_java_lang_Integer, l.l_onoff ? l.l_linger : -1);
    }
    if (opt == 15 || opt == 16) {
        struct sockaddr_in sa;
        socklen_t n = sizeof sa;
        struct in_addr a;
        if (opt == 15) {
            if (getsockname(s, (struct sockaddr *)&sa, &n)) {
                throw_socket(t, errno);
                return 0;
            }
            return new_inet(t, ntohl(sa.sin_addr.s_addr), 0);
        }
        n = sizeof a;
        if (getsockopt(s, IPPROTO_IP, IP_MULTICAST_IF, &a, &n)) {
            throw_socket(t, errno);
            return 0;
        }
        return new_inet(t, ntohl(a.s_addr), 0);
    }
    kind = sockopt(opt, &level, &name);
    if (!kind) {
        throw_socket(t, ENOPROTOOPT);
        return 0;
    }
    if (kind == 'B') {
        unsigned char v = 0;
        socklen_t n = sizeof v;
        if (getsockopt(s, level, name, &v, &n)) {
            throw_socket(t, errno);
            return 0;
        }
        return box_int(t, &K_java_lang_Byte, v);
    }
    {
        int v = 0;
        socklen_t n = sizeof v;
        if (getsockopt(s, level, name, &v, &n)) {
            throw_socket(t, errno);
            return 0;
        }
        return box_int(t, kind == 'Z' ? &K_java_lang_Boolean : &K_java_lang_Integer, kind == 'Z' ? v != 0 : v);
    }
}

void M_java_net_Socket__setSocketOptionImpl__Ljava_io_FileDescriptor_2ILjava_lang_Object_2_4V(J2cThread *t, jobj fd, jint opt,
                                                                                            jobj val)
{
    int s = fd_of(t, fd), level, name, kind, r;
    jint v = 0;
    if (s < 0) return;
    if (opt == 128) {
        struct linger l;
        if (!unbox_int(val, &v)) {
            throw_socket(t, EINVAL);
            return;
        }
        l.l_onoff = v >= 0;
        l.l_linger = v >= 0 ? v : 0;
        r = setsockopt(s, SOL_SOCKET, SO_LINGER, &l, sizeof l);
    } else if (opt == 16) {
        struct in_addr a;
        a.s_addr = htonl((uint32_t)addr_int(val));
        r = setsockopt(s, IPPROTO_IP, IP_MULTICAST_IF, &a, sizeof a);
#ifdef J2C_HAS_java_net_GenericIPMreq
    } else if (opt == 19 || opt == 20) {
        struct ip_mreq m;
        S_java_net_GenericIPMreq *g = (S_java_net_GenericIPMreq *)val;
        m.imr_multiaddr.s_addr = htonl((uint32_t)addr_int(g->f_multiaddr));
        m.imr_interface.s_addr = htonl((uint32_t)addr_int(g->f_interfaceAddr));
        r = setsockopt(s, IPPROTO_IP, opt == 19 ? IP_ADD_MEMBERSHIP : IP_DROP_MEMBERSHIP, &m, sizeof m);
#endif
    } else {
        kind = sockopt(opt, &level, &name);
        if (!kind || !unbox_int(val, &v)) {
            throw_socket(t, ENOPROTOOPT);
            return;
        }
        if (kind == 'B') {
            unsigned char b = (unsigned char)v;
            r = setsockopt(s, level, name, &b, sizeof b);
        } else {
            int i = v;
            r = setsockopt(s, level, name, &i, sizeof i);
        }
    }
    if (r) throw_socket(t, errno);
}

void M_java_net_SocketImpl__listenStreamSocketImpl__Ljava_io_FileDescriptor_2I_4V(J2cThread *t, jobj fd, jint backlog)
{
    int s = fd_of(t, fd);
    if (s >= 0 && listen(s, backlog)) throw_socket(t, errno);
}

void M_java_net_SocketImpl__acceptStreamSocketImpl__Ljava_io_FileDescriptor_2Ljava_net_SocketImpl_2Ljava_io_FileDescriptor_2I_4V(
    J2cThread *t, jobj fd, jobj impl, jobj nfd, jint timeout)
{
    int s = fd_of(t, fd), c;
    struct sockaddr_in sa;
    socklen_t n = sizeof sa;
    jobj a;
    if (s < 0 || !wait_readable(t, s, timeout)) return;
    do {
        j2c_enter_native(t);
        c = accept(s, (struct sockaddr *)&sa, &n);
        j2c_leave_native(t);
    } while (c < 0 && errno == EINTR);
    if (c < 0) {
        throw_socket(t, errno);
        return;
    }
    FD(nfd) = c;
    a = new_inet(t, ntohl(sa.sin_addr.s_addr), 0);
    if (!a) return;
    ((S_java_net_SocketImpl *)impl)->f_address = a;
    ((S_java_net_SocketImpl *)impl)->f_port = ntohs(sa.sin_port);
}

jint M_java_net_SocketImpl__availableStreamImpl__Ljava_io_FileDescriptor_2_4I(J2cThread *t, jobj fd)
{
    int s = fd_of(t, fd), n = 0;
    if (s < 0) return 0;
    if (ioctl(s, FIONREAD, &n)) {
        throw_socket(t, errno);
        return 0;
    }
    return n;
}

jint M_java_net_SocketImpl__receiveStreamImpl__Ljava_io_FileDescriptor_2_3BIII_4I(J2cThread *t, jobj fd, jobj buf, jint off,
                                                                                 jint len, jint timeout)
{
    int s = fd_of(t, fd);
    ssize_t n;
    if (s < 0 || !wait_readable(t, s, timeout)) return 0;
    do {
        j2c_enter_native(t);
        n = recv(s, (char *)J2C_ADATA(buf) + off, len, 0);
        j2c_leave_native(t);
    } while (n < 0 && errno == EINTR);
    if (n < 0) {
        throw_socket(t, errno);
        return 0;
    }
    return n == 0 && len > 0 ? -1 : (jint)n;
}

jint M_java_net_SocketImpl__sendStreamImpl__Ljava_io_FileDescriptor_2_3BII_4I(J2cThread *t, jobj fd, jobj buf, jint off,
                                                                             jint len)
{
    int s = fd_of(t, fd);
    jint done = 0;
    int err = EPIPE;
    if (s < 0) return 0;
    j2c_enter_native(t);
    while (done < len) {
        ssize_t n = send(s, (char *)J2C_ADATA(buf) + off + done, len - done, 0);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) {
            if (n < 0) err = errno;
            break;
        }
        done += (jint)n;
    }
    j2c_leave_native(t);
    if (done < len) throw_socket(t, err);
    return done;
}

void M_java_net_SocketImpl__shutdownInputImpl__Ljava_io_FileDescriptor_2_4V(J2cThread *t, jobj o, jobj fd)
{
    int s = fd_of(t, fd);
    (void)o;
    if (s >= 0 && shutdown(s, SHUT_RD)) throw_socket(t, errno);
}

void M_java_net_SocketImpl__shutdownOutputImpl__Ljava_io_FileDescriptor_2_4V(J2cThread *t, jobj o, jobj fd)
{
    int s = fd_of(t, fd);
    (void)o;
    if (s >= 0 && shutdown(s, SHUT_WR)) throw_socket(t, errno);
}

#ifdef J2C_HAS_java_net_PlainSocketImpl2
void M_java_net_PlainSocketImpl2__connectStreamSocketImpl2__Ljava_io_FileDescriptor_2IILjava_net_InetAddress_2_4V(
    J2cThread *t, jobj fd, jint port, jint tc, jobj addr)
{
    int s = fd_of(t, fd), r;
    struct sockaddr_in sa;
    (void)tc;
    if (s < 0) return;
    sockaddr_of(&sa, addr, port);
    j2c_enter_native(t);
    r = connect(s, (struct sockaddr *)&sa, sizeof sa);
    j2c_leave_native(t);
    if (r) throw_socket(t, errno);
}

jint M_java_net_PlainSocketImpl2__sendDatagramImpl2__Ljava_io_FileDescriptor_2_3BIIILjava_net_InetAddress_2_4I(
    J2cThread *t, jobj fd, jobj buf, jint off, jint len, jint port, jobj addr)
{
    int s = fd_of(t, fd);
    struct sockaddr_in sa;
    ssize_t n;
    if (s < 0) return 0;
    sockaddr_of(&sa, addr, port);
    j2c_enter_native(t);
    n = sendto(s, (char *)J2C_ADATA(buf) + off, len, 0, (struct sockaddr *)&sa, sizeof sa);
    j2c_leave_native(t);
    if (n < 0) throw_socket(t, errno);
    return (jint)n;
}

void M_java_net_PlainSocketImpl2__socketBindImpl2__Ljava_io_FileDescriptor_2ILjava_net_InetAddress_2_4V(J2cThread *t,
                                                                                                       jobj fd, jint port,
                                                                                                       jobj addr)
{
    int s = fd_of(t, fd);
    struct sockaddr_in sa;
    if (s < 0) return;
    sockaddr_of(&sa, addr, port);
    if (bind(s, (struct sockaddr *)&sa, sizeof sa)) throw_socket(t, errno);
}
#endif

#ifdef J2C_HAS_java_net_PlainDatagramSocketImpl
void M_java_net_PlainDatagramSocketImpl__oneTimeInitialization__Z_4V(J2cThread *t, jint v)
{
    (void)t;
    (void)v;
}

void M_java_net_PlainDatagramSocketImpl__createDatagramSocketImpl__Ljava_io_FileDescriptor_2Z_4V(J2cThread *t, jobj fd,
                                                                                               jint v4)
{
    (void)v4;
    create(t, fd, SOCK_DGRAM);
}

jint M_java_net_PlainDatagramSocketImpl__socketBindImpl2__Ljava_io_FileDescriptor_2IZLjava_net_InetAddress_2_4Z(
    J2cThread *t, jobj fd, jint port, jint dev, jobj addr)
{
    int s = fd_of(t, fd);
    struct sockaddr_in sa;
    (void)dev;
    if (s < 0) return 0;
    sockaddr_of(&sa, addr, port);
    if (bind(s, (struct sockaddr *)&sa, sizeof sa)) throw_socket(t, errno);
    return 0;
}

static jint recv_dgram(J2cThread *t, jobj fd, char *buf, jint len, jint timeout, int flags, struct sockaddr_in *sa)
{
    int s = fd_of(t, fd);
    socklen_t n = sizeof *sa;
    ssize_t r;
    if (s < 0 || !wait_readable(t, s, timeout)) return -1;
    do {
        j2c_enter_native(t);
        r = recvfrom(s, buf, len, flags, (struct sockaddr *)sa, &n);
        j2c_leave_native(t);
    } while (r < 0 && errno == EINTR);
    if (r < 0) {
        throw_socket(t, errno);
        return -1;
    }
    return (jint)r;
}

jint M_java_net_PlainDatagramSocketImpl__peekDatagramImpl__Ljava_io_FileDescriptor_2Ljava_net_InetAddress_2I_4I(
    J2cThread *t, jobj fd, jobj sender, jint timeout)
{
    struct sockaddr_in sa;
    char b;
    unsigned char *p;
    uint32_t a;
    if (recv_dgram(t, fd, &b, 1, timeout, MSG_PEEK, &sa) < 0) return 0;
    if (sender && INET(sender)->f_ipaddress && J2C_ALEN(INET(sender)->f_ipaddress) >= 4) {
        a = ntohl(sa.sin_addr.s_addr);
        p = J2C_ADATA(INET(sender)->f_ipaddress);
        p[0] = a >> 24;
        p[1] = a >> 16;
        p[2] = a >> 8;
        p[3] = a;
    }
    return ntohs(sa.sin_port);
}

jint M_java_net_PlainDatagramSocketImpl__receiveDatagramImpl2__Ljava_io_FileDescriptor_2Ljava_net_DatagramPacket_2_3BIIIZ_4I(
    J2cThread *t, jobj fd, jobj pkt, jobj buf, jint off, jint len, jint timeout, jint peek)
{
    struct sockaddr_in sa;
    jint n = recv_dgram(t, fd, (char *)J2C_ADATA(buf) + off, len, timeout, peek ? MSG_PEEK : 0, &sa);
    jobj a;
    if (n < 0) return 0;
    t->keep[1] = pkt;
    a = new_inet(t, ntohl(sa.sin_addr.s_addr), 0);
    t->keep[1] = 0;
    if (!a) return 0;
    if (pkt) {
        ((S_java_net_DatagramPacket *)pkt)->f_address = a;
        ((S_java_net_DatagramPacket *)pkt)->f_port = ntohs(sa.sin_port);
        ((S_java_net_DatagramPacket *)pkt)->f_length = n;
    }
    return n;
}

jint M_java_net_PlainDatagramSocketImpl__sendDatagramImpl2__Ljava_io_FileDescriptor_2_3BIIIZILjava_net_InetAddress_2_4I(
    J2cThread *t, jobj fd, jobj buf, jint off, jint len, jint port, jint dev, jint tc, jobj addr)
{
    int s = fd_of(t, fd);
    struct sockaddr_in sa;
    ssize_t n;
    (void)dev;
    (void)tc;
    if (s < 0) return 0;
    sockaddr_of(&sa, addr, port);
    j2c_enter_native(t);
    n = sendto(s, (char *)J2C_ADATA(buf) + off, len, 0, (struct sockaddr *)&sa, sizeof sa);
    j2c_leave_native(t);
    if (n < 0) throw_socket(t, errno);
    return (jint)n;
}
#endif

#ifdef J2C_HAS_com_ibm_oti_connection_datagram_Connection
jint M_com_ibm_oti_connection_datagram_Connection__netMaxDatagramImpl__Ljava_net_DatagramSocket_2_4I(J2cThread *t, jobj s)
{
    (void)t;
    (void)s;
    return 65507;
}

jint M_com_ibm_oti_connection_datagram_Connection__netNominalDatagramImpl__Ljava_net_DatagramSocket_2_4I(J2cThread *t,
                                                                                                         jobj s)
{
    (void)t;
    (void)s;
    return 8192;
}
#endif
#endif
