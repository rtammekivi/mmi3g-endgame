#include "scp.h"

typedef struct IntegritySvc {
    void *disp;
} IntegritySvc;

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value);
int CDispatcher_SendGCFStruct2Router(void *d, void *gcf);
int sIntegrity_Text(void *a, unsigned int index, const char **out) __asm__("FUN_0002c9c4");
int sIntegrity_Status(void *a, unsigned int index, const char **out) __asm__("FUN_0002ca2c");
int sIntegrity_Send(IntegritySvc *s, void *gcf, unsigned int result, unsigned int error) __asm__("FUN_0002d1c4");

int sIntegrity_Send(IntegritySvc *s, void *gcf, unsigned int result, unsigned int error)
{
    int ret = 0;
    const char *text = NULL;
    const char *status = NULL;

    if (s == NULL) {
        ret = 1;
    } else if (gcf == NULL) {
        ret = 1;
    } else {
        ret = sIntegrity_Text(s, result, &text);
        if (ret == 0) {
            ret = 7;
            if (GCFStruct_AppendIdentFV(gcf, "check_result", text) == 0) {
                ret = sIntegrity_Status(s, error, &status);
                if (ret == 0) {
                    if (GCFStruct_AppendIdentFV(gcf, "check_error", status) != 0 ||
                        CDispatcher_SendGCFStruct2Router(s->disp, gcf) != 0) {
                        ret = 7;
                    }
                } else {
                    ret = 7;
                }
            }
        }
    }
    return ret;
}
