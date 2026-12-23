#include "scp.h"

typedef struct RmssPulse {
    unsigned short type;
    unsigned short subtype;
    signed char code;
} RmssPulse;

typedef struct RmssDispatchContext {
    int a0[13];
    RmssPulse *msg;
} RmssDispatchContext;

typedef struct RmssThreadData {
    char a0[92];
    RmssDispatchContext *ctx;
    char a96[180];
    char msg[36];
    StarRec_PAL_Sema sema;
    int stop;
} RmssThreadData;

extern const char rmssFile2[] __asm__("d_00055c2c") __attribute__((visibility("hidden")));

void *memset(void *s, int c, unsigned int n);
int snprintf(char *s, unsigned int n, const char *format, ...);
char *strerror(int err);
int *__get_errno_ptr(void) __attribute__((const));
RmssDispatchContext *dispatch_block(RmssDispatchContext *ctp);
int dispatch_handler(RmssDispatchContext *ctp);
int StarRec_PAL_SemaSignal(StarRec_PAL_Sema sema);
void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
void *sRmss_RmDispatchThread(void *arg) __asm__("FUN_0003ab44");

void *sRmss_RmDispatchThread(void *arg)
{
    RmssThreadData *pRmss = arg;
    RmssThreadData *p;
    RmssDispatchContext *ctx;
    char text[256];
    const char *name;
    register int keep __asm__("r13");

    memset(text, 0, sizeof(text));
    p = pRmss;
    name = "UNKNOWN";
    if (pRmss == NULL) {
        CDM_ThrowMsg(NULL, "sRmss_RmDispatchThread(): invalid parameter \"pRmss\".", rmssFile2, 999, 1, 1);
    } else if (StarRec_PAL_SemaSignal(pRmss->sema) != 0) {
        CDM_ThrowMsg(pRmss->msg, "sRmss_RmDispatchThread(): StarRec_PAL_SemaSignal() failed.", rmssFile2, 1008, 1, 1);
    } else {
        while (p->stop == 0) {
            p->ctx = dispatch_block(p->ctx);
            if (p->ctx == NULL) {
                CDM_ThrowMsg(p->msg, "sRmss_RmDispatchThread(): dispatch_block() failed.", rmssFile2, 1024, 1, 1);
            } else if (p->stop == 1) {
                CDM_ThrowMsg(p->msg, "sRmss_RmDispatchThread(): end received.", rmssFile2, 1029, 0, 0);
            } else if (dispatch_handler(p->ctx) != 0) {
                ctx = p->ctx;
                if (ctx->msg != NULL && ctx->msg->type == 0) {
                    switch (ctx->msg->code) {
                    case -32:
                        name = "_PULSE_CODE_UNBLOCK";
                        break;
                    case -33:
                        name = "_PULSE_CODE_DISCONNECT";
                        break;
                    case -34:
                        name = "_PULSE_CODE_THREADDEATH";
                        break;
                    case -35:
                        name = "_PULSE_CODE_COIDDEATH";
                        break;
                    case -36:
                        name = "_PULSE_CODE_NET_ACK";
                        break;
                    case -37:
                        name = "_PULSE_CODE_NET_UNBLOCK";
                        break;
                    case -38:
                        name = "_PULSE_CODE_NET_DETACH";
                        break;
                    default:
                        name = "UNKNOWN PULSE TYPE";
                        break;
                    }
                }
                __asm__ ("" : : "r" (keep));
                snprintf(text, sizeof(text),
                         "sRmss_RmDispatchThread(): received message was not handled (msg_type=%d / msg_sub_type=\"%s\" / errno=%d[\"%s\"])",
                         ctx->msg->type, name, *__get_errno_ptr(), strerror(*__get_errno_ptr()));
                CDM_ThrowMsg(p->msg, text, rmssFile2, 1085, 0, 0);
            }
        }
    }
    return NULL;
}
