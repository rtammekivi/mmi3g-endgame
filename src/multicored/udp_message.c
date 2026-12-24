#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include "addr_trace.h"
#include "conn.h"
#include "mc_log.h"

typedef struct udp_priv {
    struct sockaddr_in address;
    int address_len;
    int protocol;
    int f18;
} udp_priv_t;

extern unsigned int net_masks[] __asm__("d_080602d0");
extern int net_nmasks __asm__("d_080603dc");
extern int net_sent[] __asm__("d_080603e0");

struct sockaddr_in *sockaddr_inet(struct sockaddr *sa) __asm__("FUN_080555c0");
int udp_send(conn_socket_t *sock, struct sockaddr_in *address, const char *text, int size) __asm__("FUN_08058c60");
int udp_fail(mc_config_t *config, conn_socket_t *sock, const char *text) __asm__("FUN_08058c00");
int udp_receive(mc_config_t *config, conn_socket_t *sock) __asm__("FUN_08058f40");

int udp_send(conn_socket_t *sock, struct sockaddr_in *address, const char *text, int size)
{
    addr_trace_t *t = addr_traces;
    int ret = -1;
    int sent = 0;
    struct sockaddr_in *to;

    if (sock != NULL && sock->fd >= 0) {
        if (address != NULL) {
            to = sockaddr_inet((struct sockaddr *)address);
            MC_DEBUG(0, 0x40000, "udp: sending to %d.%d.%d.%d, port %d, fd %d\n", ntohl(to->sin_addr.s_addr) >> 24,
                     (ntohl(to->sin_addr.s_addr) & 0xff0000) >> 16, (ntohl(to->sin_addr.s_addr) & 0xff00) >> 8,
                     ntohl(to->sin_addr.s_addr) & 0xff, ntohs(to->sin_port), sock->fd);
            ret = sendto(sock->fd, text, size, 0, (struct sockaddr *)to, sizeof(*to));
            if (ret < 0)
                mc_print(0, "udp: %s\n", strerror(errno));
        } else if (sock->priv != NULL) {
            to = sockaddr_inet(sock->priv);
            for (; t != NULL; t = t->next) {
                MC_DEBUG(1, 0x40000, "udp: checking %s, flags %08x, nmask %08x\n", t->name, t->flags, t->dest);
                if ((t->flags & 7) == 3) {
                    to->sin_addr.s_addr = ~t->dest | t->addr;
                    MC_DEBUG(0, 0x40000, "udp: sending to %d.%d.%d.%d, port %d\n", ntohl(to->sin_addr.s_addr) >> 24,
                             (ntohl(to->sin_addr.s_addr) & 0xff0000) >> 16,
                             (ntohl(to->sin_addr.s_addr) & 0xff00) >> 8, ntohl(to->sin_addr.s_addr) & 0xff,
                             ntohs(to->sin_port));
                    ret = sendto(sock->fd, text, size, 0, (struct sockaddr *)to, sizeof(*to));
                    if (ret < 0)
                        mc_print(0, "udp: %s\n", strerror(errno));
                    else
                        sent++;
                }
            }
            if (sent > 0)
                ret = sent;
        } else {
            mc_print(0, "udp: socket was not properly initialised\n");
            return -1;
        }
    }
    return ret;
}

int udp_receive(mc_config_t *config, conn_socket_t *sock)
{
    char text[0x200];
    char *name;
    int match = 0;
    addr_trace_t *t = addr_traces;
    unsigned int now = mc_time_ms();
    int n;
    int len;
    int i;
    int j;
    struct sockaddr_in *from;

    n = recvfrom(sock->fd, text, sizeof(text) - 4, 0, sock->priv, &((udp_priv_t *)sock->priv)->address_len);
    if (n > 0) {
        from = sockaddr_inet(sock->priv);
        MC_DEBUG(1, 0x40000, "udp: received %d from %d.%d.%d.%d, port %d, fd %d\n", n,
                 ntohl(from->sin_addr.s_addr) >> 24, (ntohl(from->sin_addr.s_addr) & 0xff0000) >> 16,
                 (ntohl(from->sin_addr.s_addr) & 0xff00) >> 8, ntohl(from->sin_addr.s_addr) & 0xff,
                 ntohs(from->sin_port), sock->fd);
        text[n] = '\0';
        if (n > 3)
            j = 4;
        else
            j = n;
        if (strncmp(text, "moin", j) == 0) {
            len = snprintf(text, 32, "Will i dream?\n[%d]\n", now);
            if (udp_send(sock, sock->priv, text, len) < 0)
                return udp_fail(config, sock, "FAILED sending reply");
            return 0;
        }
        for (; t != NULL; t = t->next) {
            if (from->sin_addr.s_addr == t->addr) {
                MC_DEBUG(1, 0x40000, "udp: broadcast from %s (ourself)...\n", t->name);
                return 0;
            }
        }
        if (n > 13)
            j = 14;
        else
            j = n;
        if (strncmp(text, "Will i dream?\n", j) == 0) {
            i = 14;
            if (i < n && text[i] == '[') {
                do {
                    i++;
                    if (text[i] == ']') {
                        i++;
                        match = 1;
                        break;
                    }
                } while (i < n);
            }
            if (net_nmasks == 0) {
                MC_DEBUG(2, 0x40000, "g_addrlist_ents = %d\n", net_nmasks);
                return 0;
            }
            j = 0;
            do {
                if (ntohl(from->sin_addr.s_addr) == net_masks[j]) {
                    match++;
                    break;
                }
                j++;
            } while (j < net_nmasks);
            if (match > 1 && now - net_sent[j] >= 250) {
                len = snprintf(text + i, 64, "[%d]\n", now);
                t = addr_traces;
                n = i + len;
                for (; t != NULL; t = t->next) {
                    if (t->flags >> 24 & 1) {
                        MC_DEBUG(0, 0x40000, "udp: sending to HU at %s %d.%d.%d.%d, port %d\n", t->name,
                                 ntohl(from->sin_addr.s_addr) >> 24, (ntohl(from->sin_addr.s_addr) & 0xff0000) >> 16,
                                 (ntohl(from->sin_addr.s_addr) & 0xff00) >> 8, ntohl(from->sin_addr.s_addr) & 0xff,
                                 ntohs(from->sin_port));
                        break;
                    }
                }
                if (t != NULL) {
                    if (udp_send(sock, from, text, n) < 0)
                        return udp_fail(config, sock, "FAILED sending broadcast");
                    name = text + 10;
                    memcpy(name, t->name, 3);
                    text[13] = ':';
                    len = strlen(name);
                    i = 0;
                    text[len + 10] = i;
                    for (; i < mc_config.nconns; i++)
                        mc_print(0, "%s\n", name);
                    net_sent[j] = now;
                } else {
                    MC_DEBUG(0, 0x40000, "udp: no nif entry\n");
                }
            }
        } else {
            MC_DEBUG(0, 0x40000, "udp: some other error\n");
        }
    } else if (n < 0 && errno != EAGAIN && errno != EINTR) {
        return udp_fail(config, sock, strerror(errno));
    }
    return 0;
}
