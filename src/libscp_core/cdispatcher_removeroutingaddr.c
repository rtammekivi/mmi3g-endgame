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
int CDispatcher_RemoveRoutingAddr(RouteDisp *d, const char *svcName, const char *addr);
extern const char addrKey[] __asm__("d_0004357c") __attribute__((visibility("hidden")));
extern const char rackTerm[] __asm__("d_000428c0") __attribute__((visibility("hidden")));

int CDispatcher_RemoveRoutingAddr(RouteDisp *d, const char *svcName, const char *addr)
{
    int ret = 0;
    RouteAddr *prev = NULL;
    int removed = 0;
    RouteAddr *n;
    unsigned int t;
    char *msg;
    int len;

    if (d == NULL) {
        ret = 2;
    } else if (svcName == NULL) {
        CDChannel_SendError2Router(d->chan, "CDispatcher_RemoveRoutingAddr(): invalid parameter 'pSvcName'.");
        ret = 2;
    } else if (*svcName == 0) {
        CDChannel_SendError2Router(d->chan, "CDispatcher_RemoveRoutingAddr(): invalid parameter '(*pSvcName)'.");
        ret = 2;
    } else if (addr == NULL) {
        CDChannel_SendError2Router(d->chan, "CDispatcher_RemoveRoutingAddr(): invalid parameter 'pRoutingAddr'.");
        ret = 2;
    } else if (*addr == 0) {
        CDChannel_SendError2Router(d->chan, "CDispatcher_RemoveRoutingAddr(): invalid parameter '(*pRoutingAddr)'.");
        ret = 2;
    } else {
        if ((t = (unsigned int)d->routes) != 0) {
        n = (RouteAddr *)t;
        do {
            if (StarRec_PAL_strcmp(n->addr, addr) == 0) {
                n->refs--;
                if (n->refs == 0) {
                    removed = 1;
                    if (prev == NULL) {
                        d->routes = d->routes->next;
                        internStarRec_PAL_free(n->addr);
                        n->addr = NULL;
                        internStarRec_PAL_free(n);
                    } else {
                        prev->next = n->next;
                        internStarRec_PAL_free(n->addr);
                        n->addr = NULL;
                        internStarRec_PAL_free(n);
                    }
                }
                n = NULL;
            } else {
                prev = n;
                n = n->next;
            }
        } while (n != NULL);
        }
        if (removed == 1) {
            len = StarRec_PAL_strlen("CTRL URGA ") + StarRec_PAL_strlen(svcName) + StarRec_PAL_strlen(addrKey)
                + StarRec_PAL_strlen(addr) + StarRec_PAL_strlen(rackTerm);
            msg = internStarRec_PAL_malloc(len + 1);
            if (msg == NULL) {
                CDChannel_SendError2Router(d->chan, "CDispatcher_RemoveRoutingAddr(): no memory available.");
                ret = 5;
            } else {
                StarRec_PAL_strcpy(msg, "CTRL URGA ");
                StarRec_PAL_strcat(msg, svcName);
                StarRec_PAL_strcat(msg, addrKey);
                StarRec_PAL_strcat(msg, addr);
                StarRec_PAL_strcat(msg, rackTerm);
                if (CDChannel_SendMsg2Router(d->chan, msg) != 0) {
                    CDChannel_SendError2Router(d->chan,
                                               "CDispatcher_RemoveRoutingAddr(): CDChannel_SendMsg2Router() failed.");
                    ret = 4;
                }
                internStarRec_PAL_free(msg);
            }
        }
    }
    return ret;
}
