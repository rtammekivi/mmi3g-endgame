/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_Instance {
    void *owner;
};

struct DA_vcBuf {
    int pad0;
    char prop[0x801];
    char line[0x1001];
    char pend[1];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int DataAccess_OppWrite_Call(struct DA_Instance *da, void *pOppObject, void *pParserObject,
                             const char *pSysCallName, int handle, int *pResponse) __asm__("FUN_080bbce8");

extern const char msg_badOppObject[] __asm__("s_082e1ac4");
extern const char msg_badParserObject[] __asm__("s_082e1b00");
extern const char msg_badSysCallName[] __asm__("s_082e1b40");
extern const char msg_badResponse[] __asm__("s_082e1b80");
extern const char msg_strncpyFailed[] __asm__("s_082e1bbc");

int DA_vcExport_CheckSendVCardBuf(struct DA_Instance *self, void *pOppObject, struct DA_vcBuf *pParserObject,
                                  const char *pSysCallName, int mode, int *pResponse) __asm__("FUN_080c0690");

int DA_vcExport_CheckSendVCardBuf(struct DA_Instance *self, void *pOppObject, struct DA_vcBuf *pParserObject,
                                  const char *pSysCallName, int mode, int *pResponse)
{
    int ret = 0;
    char *prop;
    char *pend;
    char *end;
    unsigned int len;
    unsigned int plen;
    unsigned int avail;
    int last;
    int r;
    unsigned int limit = 0x708;

    if (self == 0)
        ret = 1;
    else if (self->owner == 0)
        ret = 1;
    else if (pOppObject == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_badOppObject);
    } else if (pParserObject == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_badParserObject);
    } else if (pSysCallName == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_badSysCallName);
    } else if (pResponse == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_badResponse);
    } else {
        __asm__ ("" : : "r" (pParserObject));
        prop = pParserObject->prop;
        pend = pParserObject->pend;
        len = StarRec_PAL_strlen(prop);
        avail = 0x801 - len;
        plen = StarRec_PAL_strlen(pend);
        end = prop + len;
        last = 1;
        if (mode == 3)
            last = 0;
        if (plen < avail && len < limit) {
            if (StarRec_PAL_strncpy(end, pend, plen) == 0) {
                CDispatcher_SendError2Router(self->owner, msg_strncpyFailed);
                ret = 1;
            } else
                StarRec_PAL_strlen(prop);
        } else {
            if (DataAccess_OppWrite_Call(self, pOppObject, pParserObject, pSysCallName, 1, pResponse) == 0) {
                if (*pResponse == 0) {
                    StarRec_PAL_memset(prop, 0, 0x801);
                    StarRec_PAL_memset(pParserObject->line, 0, 0x1001);
                    end = prop + StarRec_PAL_strlen(prop);
                } else {
                    int ok;
                    if (*pResponse == 1)
                        ok = 0;
                    else
                        ok = 1;
                    ret = ok;
                }
            }
            if (StarRec_PAL_strncpy(end, pend, plen) == 0) {
                CDispatcher_SendError2Router(self->owner, msg_strncpyFailed);
                ret = 1;
            } else
                StarRec_PAL_strlen(prop);
        }
        if (mode == 1 || mode == 3) {
            r = DataAccess_OppWrite_Call(self, pOppObject, pParserObject, pSysCallName, last, pResponse);
            if (r != 0) {
                ret = 0;
                if (r != 4)
                    ret = 1;
            } else if (*pResponse == 0) {
                StarRec_PAL_memset(pParserObject->prop, 0, 0x801);
                ret = 0;
                StarRec_PAL_memset(pParserObject->line, 0, 0x1001);
                StarRec_PAL_strlen(prop);
            } else {
                int ok;
                if (*pResponse == 1)
                    ok = 0;
                else
                    ok = 1;
                ret = ok;
            }
        }
    }
    return ret;
}
