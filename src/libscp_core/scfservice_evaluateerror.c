#include "scp.h"

typedef struct EvSvc {
    void *disp;
    int a4[3];
    int mode;
} EvSvc;

typedef struct EvStr {
    char *text;
} EvStr;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendInfo2Router(void *d, const char *text);
int dynstring_init(EvStr **pds);
int dynstring_append(EvStr *ds, const char *format, ...);
int dynstring_deInit(EvStr **pds);
int StarRecSCF_GetState(void *h, int *a, int *line);
int sSCFService_EvaluateSCFError(EvSvc *s, void *h, int *state, const char *file, int *out) __asm__("FUN_00027b54");

int sSCFService_EvaluateSCFError(EvSvc *s, void *h, int *state, const char *file, int *out)
{
    int ret = 0;
    int failed = 0;
    int x = 0;
    int line = 0;
    EvStr *ds = NULL;

    if (s == NULL) {
        ret = 2;
    } else if (out == NULL) {
        ret = 3;
    } else if (state == NULL) {
        ret = 3;
    } else if (h == NULL) {
        ret = 3;
    } else if (*state == 6) {
        *out = 0;
        if (dynstring_init(&ds) != 0) {
            CDispatcher_SendError2Router(s->disp, "sSCFService_EvaluateSCFError(): StarRecSCF_CheckNextLine() failed.");
            failed = 1;
        } else if (StarRecSCF_GetState(h, &x, &line) != 0) {
            CDispatcher_SendError2Router(s->disp, "sSCFService_EvaluateSCFError(): StarRecSCF_GetState() failed.");
            failed = 1;
        } else if (dynstring_append(ds, "Format error in SCF file %s, line %d.\n", file, line) != 0) {
            CDispatcher_SendError2Router(s->disp, "sSCFService_EvaluateSCFError(): dynstring_append() failed.");
            failed = 1;
        }
        if (s->mode == 1) {
            if (failed != 0) {
                CDispatcher_SendError2Router(s->disp, "StarRecSCF_CheckNextLine() failed.");
            } else {
                CDispatcher_SendError2Router(s->disp, ds->text);
            }
        } else {
            if (failed != 0) {
                CDispatcher_SendInfo2Router(s->disp, "StarRecSCF_CheckNextLine() failed.");
            } else {
                CDispatcher_SendInfo2Router(s->disp, ds->text);
            }
            *state = 0;
        }
    }
    if (ds != NULL && dynstring_deInit(&ds) != 0) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_EvaluateSCFError(): dynstring_deInit() failed.");
    }
    return ret;
}
