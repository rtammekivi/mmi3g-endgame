#include "scp.h"

typedef struct TfData {
    char *name;
    void *file;
    int a8;
    int a12;
    char *path;
    char *buffer;
} TfData;

typedef struct TfMon {
    void *disp;
    int a4[39];
    void *files;
} TfMon;

extern const char monitorFile[] __attribute__((visibility("hidden")));

int StarRec_LL_remove(void *list, void *item);
int StarRec_PAL_fclose(void *file);
int sMonitorSvc_ToFileCloseElem(TfMon *m, TfData **pp) __asm__("FUN_00018c04");

int sMonitorSvc_ToFileCloseElem(TfMon *m, TfData **pp)
{
    int ret = 0;
    int rc;

    if (m == NULL) {
        CDC_ThrowMsg(NULL, "sMonitorSvc_ToFileCloseElem(): invalid parameter \"pMonitor\".", monitorFile, 2967, 1, 1);
        ret = 1;
    } else if (pp == NULL) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileCloseElem(): invalid parameter \"ppToFileData\".", monitorFile, 2973,
                     1, 1);
        ret = 1;
    } else if (*pp == NULL) {
        CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileCloseElem(): invalid parameter \"(*ppToFileData)\".", monitorFile,
                     2979, 1, 1);
        ret = 1;
    } else {
        rc = StarRec_LL_remove(m->files, *pp);
        if (rc != 0 && rc != 3) {
            CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileCloseElem(): StarRec_LL_remove() failed.", monitorFile, 2992, 1,
                         1);
            ret = 1;
        } else {
            if ((*pp)->file != NULL) {
                if (StarRec_PAL_fclose((*pp)->file) != 0) {
                    CDC_ThrowMsg(m->disp, "sMonitorSvc_ToFileCloseElem(): StarRec_PAL_fclose() failed.", monitorFile,
                                 3005, 1, 1);
                    ret = 1;
                }
            }
            if (ret == 0) {
                if ((*pp)->name != NULL) {
                    internStarRec_PAL_free((*pp)->name);
                    (*pp)->name = NULL;
                }
                if ((*pp)->path != NULL) {
                    internStarRec_PAL_free((*pp)->path);
                    (*pp)->path = NULL;
                }
                if ((*pp)->buffer != NULL) {
                    internStarRec_PAL_free((*pp)->buffer);
                    (*pp)->buffer = NULL;
                }
                internStarRec_PAL_free(*pp);
                *pp = NULL;
            }
        }
    }
    return ret;
}
