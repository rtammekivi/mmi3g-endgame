#include "scp.h"

typedef struct EvtMgr {
    void *list;
    void *disp;
} EvtMgr;

typedef struct EvtItem {
    const char *name;
    void *list;
} EvtItem;

void *StarRec_PAL_memset(void *s, int c, unsigned int n);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strcat(char *dst, const char *src);
int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendInfo2Router(void *d, const char *text);
int CDispatcher_SendGCFStruct2Router(void *d, void *gcf);
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **gcf);
int GCFStruct_FreeGCFStruct(void *gcf);
int StarRec_LL_getFirst(void *ll, void *item);
int StarRec_LL_getNext(void *ll, void *item);

int EventMgr_Send(EvtMgr *m, const char *name, void *arg, int (*compose)(void *gcf, void *arg))
{
    int ret = 0;
    EvtItem *item = NULL;
    const char *dest = NULL;
    void *gcf = NULL;
    int search = 1;

    if (m == NULL) {
        ret = 2;
    } else if (name == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, "EventMgr_Send(), invalid parameter \"pEventName\".");
    } else {
        int rc = StarRec_LL_getFirst(m->list, &item);
        if (rc == 3) {
            ret = 3;
        } else if (rc != 0) {
            ret = 1;
            item = NULL;
            CDispatcher_SendError2Router(m->disp, "EventMgr_Send(), function call StarRec_LL_getFirst() failed.");
        } else {
            while (search == 1) {
                if (StarRec_PAL_strcmp(name, item->name) == 0) {
                    search = 0;
                } else {
                    item = NULL;
                    int rc = StarRec_LL_getNext(m->list, &item);
                    if (rc == 3) {
                        search = 0;
                        ret = 3;
                    } else if (rc != 0) {
                        search = 0;
                        ret = 1;
                        item = NULL;
                        CDispatcher_SendError2Router(m->disp,
                                                     "EventMgr_Send(), function call StarRec_LL_getNext() failed.");
                    }
                }
            }
        }
        if (ret == 3) {
            char text[128];

            StarRec_PAL_memset(text, 0, 128);
            StarRec_PAL_strcpy(text, "EventMgr_Send(), no destination defined for event ");
            if (StarRec_PAL_strlen(text) + StarRec_PAL_strlen(name) < sizeof(text)) {
                StarRec_PAL_strcat(text, name);
            }
            if (StarRec_PAL_strlen(text) + StarRec_PAL_strlen(".") < sizeof(text)) {
                StarRec_PAL_strcat(text, ".");
            }
            CDispatcher_SendInfo2Router(m->disp, text);
        } else if (ret == 0 && item != NULL) {
            int rc = StarRec_LL_getFirst(item->list, &dest);
            if (rc == 3) {
                ret = 3;
            } else if (rc != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->disp, "EventMgr_Send(), function call StarRec_LL_getFirst() failed.");
            } else if (dest == NULL) {
                ret = 3;
            } else {
                do {
                    int rc = GCFStruct_CreateEvnt(dest, item->name, &gcf);
                    if (rc != 0) {
                        ret = 1;
                        dest = NULL;
                        CDispatcher_SendError2Router(m->disp, "EventMgr_Send(), GCFStruct_CreateEvnt() failed.");
                    } else {
                        if (compose != NULL) {
                            ret = compose(gcf, arg);
                            if (ret != 0) {
                                GCFStruct_FreeGCFStruct(gcf);
                                ret = 1;
                                dest = NULL;
                                CDispatcher_SendError2Router(m->disp,
                                                             "EventMgr_Send(), fpEventDataComposeFunc() failed.");
                            }
                        }
                        if (ret == 0) {
                            if (CDispatcher_SendGCFStruct2Router(m->disp, gcf) != 0) {
                                GCFStruct_FreeGCFStruct(gcf);
                                ret = 1;
                                dest = NULL;
                                CDispatcher_SendError2Router(m->disp,
                                                             "EventMgr_Send(), CDispatcher_SendGCFStruct2Router() "
                                                             "failed.");
                            } else {
                                gcf = NULL;
                            }
                            if (ret == 0) {
                                dest = NULL;
                                int rc = StarRec_LL_getNext(item->list, &dest);
                                if (rc != 0 && rc != 3) {
                                    ret = 1;
                                    dest = NULL;
                                    CDispatcher_SendError2Router(m->disp,
                                                                 "EventMgr_Send(), function call StarRec_LL_getNext() "
                                                                 "failed.");
                                }
                            }
                        }
                    }
                } while (dest != NULL);
            }
        }
    }
    return ret;
}
