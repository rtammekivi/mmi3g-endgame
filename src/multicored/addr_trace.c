#include <netinet/in.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <net/if.h>
#include "conn.h"
#include "mc_log.h"

typedef struct addr_trace {
    char *name;
    unsigned int flags;
    unsigned int addr;
    unsigned int dest;
    struct addr_trace *next;
} addr_trace_t;

extern addr_trace_t *addr_traces __asm__("d_080606b4");
extern unsigned int net_masks[] __asm__("d_080602d0");
extern int net_nmasks __asm__("d_080603dc");

struct sockaddr_in *sockaddr_inet(struct sockaddr *sa) __asm__("FUN_080555c0");
int addr_trace_clear(void) __asm__("FUN_080555e0");

struct sockaddr_in *sockaddr_inet(struct sockaddr *sa)
{
    return (struct sockaddr_in *)sa;
}

int addr_trace_clear(void)
{
    addr_trace_t *p = addr_traces;
    addr_trace_t *next;

    mc_signals = (mc_signals & ~0xf) | 0x10;
    while (p != NULL) {
        next = p;
        p = p->next;
        MC_DEBUG(0, 0x80000, "clearing %s\n", next->name);
        free(next->name);
        free(next);
    }
    addr_traces = NULL;
    MC_DEBUG(0, 0x80000, "list clear, flags %08x\n", mc_signals);
    return 0;
}
