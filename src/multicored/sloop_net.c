#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>
#include "addr_trace.h"
#include "conn.h"
#include "mc_log.h"

struct ifaddrs {
    struct ifaddrs *ifa_next;
    char *ifa_name;
    unsigned int ifa_flags;
    struct sockaddr *ifa_addr;
    struct sockaddr *ifa_netmask;
    struct sockaddr *ifa_dstaddr;
    void *ifa_data;
};

int getifaddrs(struct ifaddrs **addrs);
void freeifaddrs(struct ifaddrs *addrs);

int addr_trace_add(struct ifaddrs *ifa, int unused) __asm__("FUN_08055700");
int sloop_check_net(void) __asm__("FUN_08055a20");

int sloop_check_net(void)
{
    struct ifaddrs *addrs;
    struct ifaddrs *ifa;
    addr_trace_t *t;
    int changes = 0;
    unsigned int flags = 0;
    unsigned int keep;
    unsigned int changed;

    if (getifaddrs(&addrs) < 0)
        return -1;
    MC_DEBUG(0, 0x80000, "sloop_check_net(), g_flags 0x%08x\n", mc_signals);
    for (ifa = addrs; ifa != NULL; ifa = ifa->ifa_next)
        addr_trace_add(ifa, 0);
    freeifaddrs(addrs);
    if (addr_traces != NULL) {
        for (t = addr_traces; t != NULL; t = t->next) {
            changed = ((t->flags & 0xff00) >> 8) ^ (t->flags & 0xff);
            keep = t->flags & 0xff000000;
            t->flags = ((t->flags & 0xff00) >> 8) | keep;
            MC_DEBUG(1, 0x80000, "%s\t%d.%d.%d.%d, flags %08x, nflags %08x, cflags %08x\n", t->name,
                     (ntohl(t->addr) & 0xff000000) >> 24, (ntohl(t->addr) & 0xff0000) >> 16,
                     (ntohl(t->addr) & 0xff00) >> 8, ntohl(t->addr) & 0xff, t->flags, changed, keep);
            if (changed != 0) {
                changes++;
                mc_print(0, "%s\t%d.%d.%d.%d\t%d.%d.%d.%d\n", t->name, (ntohl(t->addr) & 0xff000000) >> 24,
                         (ntohl(t->addr) & 0xff0000) >> 16, (ntohl(t->addr) & 0xff00) >> 8, ntohl(t->addr) & 0xff,
                         (ntohl(t->dest) & 0xff000000) >> 24, (ntohl(t->dest) & 0xff0000) >> 16,
                         (ntohl(t->dest) & 0xff00) >> 8, ntohl(t->dest) & 0xff);
            }
            if (t->flags & 4) {
                MC_DEBUG(1, 0x80000, "%s:\tLOOPBACK\n", t->name);
                flags |= 2;
            }
            if (t->flags & 2) {
                MC_DEBUG(1, 0x80000, "%s:\tRUNNING\n", t->name);
            } else {
                MC_DEBUG(1, 0x80000, "%s:\tNOT RUNNING\n", t->name);
            }
            if (t->flags & 0x10) {
                MC_DEBUG(1, 0x80000, "%s:\tLINK up\n", t->name);
                flags |= 4;
            } else {
                MC_DEBUG(1, 0x80000, "%s:\tLINK down\n", t->name);
            }
            if (t->flags & 1) {
                MC_DEBUG(1, 0x80000, "%s:\tis UP\n", t->name);
                flags |= 4;
            } else {
                MC_DEBUG(1, 0x80000, "%s:\tis DOWN\n", t->name);
            }
            if (t->flags & 0x20) {
                MC_DEBUG(1, 0x80000, "%s:\tINET\n", t->name);
            } else {
                MC_DEBUG(1, 0x80000, "%s:\tINET lost\n", t->name);
            }
            if (t->addr != 0 && (t->flags & 0x23) == 0x23 && strncmp(t->name, "lo0", 3) != 0)
                flags |= 8;
            if ((t->flags & 0x21) == 0x21)
                flags |= 3;
            MC_DEBUG(1, 0x80000, "new_g_flags 0x%08x, p_nif->flags 0x%08x\n", flags, t->flags);
        }
    }
    if ((flags & 0xf) != (mc_signals & 0xf)) {
        MC_DEBUG(1, 0x80000, "changed flags %08x\n", (flags & 0xf) ^ (mc_signals & 0xf));
        mc_signals = (mc_signals & ~0xf) | (flags & 0xf);
        if (changes == 0)
            changes = 1;
    }
    MC_DEBUG(0, 0x80000, "new_g_flags 0x%08x, g_proc_chg_flags 0x%08x, n %d\n", flags, mc_signals, changes);
    return changes;
}
