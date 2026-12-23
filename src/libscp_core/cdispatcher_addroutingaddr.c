#include "cdchannel.h"

typedef struct RouteAddr {
    char *addr;
    int refs;
    struct RouteAddr *next;
} RouteAddr;

typedef struct RouteDisp {
    CDChannel *chan;
    int a4[6];
    RouteAddr *routes;
} RouteDisp;

int CDChannel_SendMsg2Router(CDChannel *chan, const char *msg);
int CDispatcher_AddRoutingAddr(RouteDisp *d, const char *svcName, const char *addr);
extern const char rackTerm[] __asm__("d_000428c0") __attribute__((visibility("hidden")));

static const char badSvcName[] __attribute__((aligned(4))) =
    "CDispatcher_AddRoutingAddr(): invalid parameter 'pSvcName'.";
static const char emptySvcName[] __attribute__((aligned(4))) =
    "CDispatcher_AddRoutingAddr(): invalid parameter '(*pSvcName)'.";
static const char badAddr[] __attribute__((aligned(4))) =
    "CDispatcher_AddRoutingAddr(): invalid parameter 'pRoutingAddr'.";
static const char emptyAddr[] __attribute__((aligned(4))) =
    "CDispatcher_AddRoutingAddr(): invalid parameter '(*pRoutingAddr)'.";
static const char regaHead[] __attribute__((aligned(4))) = "CTRL REGA ";
const char addrKey[] __asm__("d_0004357c") __attribute__((visibility("hidden"), aligned(4))) = " ADDR=";
static const char noMemory[] __attribute__((aligned(4))) = "CDispatcher_AddRoutingAddr(): no memory available.";
static const char sendFailed[] __attribute__((aligned(4))) =
    "CDispatcher_AddRoutingAddr(): CDChannel_SendMsg2Router() failed.";

int CDispatcher_AddRoutingAddr(RouteDisp *d, const char *svcName, const char *addr)
{
    int ret = 0;
    int found = 0;
    RouteAddr *n;
    char *msg;
    int len;

    if (d == NULL) {
        ret = 2;
    } else if (svcName == NULL) {
        CDChannel_SendError2Router(d->chan, badSvcName);
        ret = 2;
    } else if (*svcName == 0) {
        CDChannel_SendError2Router(d->chan, emptySvcName);
        ret = 2;
    } else if (addr == NULL) {
        CDChannel_SendError2Router(d->chan, badAddr);
        ret = 2;
    } else if (*addr == 0) {
        CDChannel_SendError2Router(d->chan, emptyAddr);
        ret = 2;
    } else {
        n = d->routes;
        while (n != NULL) {
            if (StarRec_PAL_strcmp(addr, n->addr) == 0) {
                found = 1;
                n->refs++;
                n = NULL;
            } else {
                n = n->next;
            }
        }
        if (found == 0) {
            len = StarRec_PAL_strlen(regaHead) + StarRec_PAL_strlen(svcName) + StarRec_PAL_strlen(addrKey)
                + StarRec_PAL_strlen(addr) + StarRec_PAL_strlen(rackTerm);
            msg = internStarRec_PAL_malloc(len + 1);
            if (msg == NULL) {
                CDChannel_SendError2Router(d->chan, noMemory);
                ret = 5;
            } else {
                StarRec_PAL_strcpy(msg, regaHead);
                StarRec_PAL_strcat(msg, svcName);
                StarRec_PAL_strcat(msg, addrKey);
                StarRec_PAL_strcat(msg, addr);
                StarRec_PAL_strcat(msg, rackTerm);
                if (CDChannel_SendMsg2Router(d->chan, msg) != 0) {
                    CDChannel_SendError2Router(d->chan, sendFailed);
                    ret = 4;
                }
                internStarRec_PAL_free(msg);
            }
            if (ret == 0) {
                n = internStarRec_PAL_calloc(1, sizeof(RouteAddr));
                if (n == NULL) {
                    CDChannel_SendError2Router(d->chan, noMemory);
                    ret = 5;
                } else {
                    len += StarRec_PAL_strlen(addr);
                    n->addr = internStarRec_PAL_calloc(len + 1, 1);
                    if (n->addr == NULL) {
                        CDChannel_SendError2Router(d->chan, noMemory);
                        ret = 5;
                    } else {
                        StarRec_PAL_memcpy(n->addr, addr, len);
                        n->refs = 1;
                        n->next = d->routes;
                        d->routes = n;
                    }
                }
            }
        }
    }
    return ret;
}
