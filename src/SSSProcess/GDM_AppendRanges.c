/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct GdmRange {
    int start;
    int end;
    int conf;
    void *fv;
};

struct GdmRanges {
    struct GdmRange *items;
    int n;
};

int GCFStruct_InitListFV(void **list, const char *name);
int GCFStruct_InitFV(void **fv, const char *name);
int GCFStruct_setFVValueInteger(void *fv, int value);
int GCFStruct_AppendListFV(void *list, void *fv);
int GCFStruct_FreeFV(void *fv);
int GDM_AppendFvList(void *list, void *ctx, void *fv) __asm__("FUN_08051640");

extern const char str_start[] __asm__("s_0811c2d4");
extern const char str_end[] __asm__("s_0811c2dc");
extern const char str_conf[] __asm__("s_0811c2e0");
extern const char str_fv[] __asm__("s_0811c2e8");

int GDM_AppendRanges(void *resp, void *ctx, struct GdmRanges *rg) __asm__("FUN_080519c4");

int GDM_AppendRanges(void *resp, void *ctx, struct GdmRanges *rg)
{
    int ret = 0;
    void *lst = 0;
    void *fv = 0;
    int i;

    if (resp == 0 || ctx == 0) {
        ret = 2;
    } else if (rg != 0) {
    for (i = 0; i < rg->n && ret == 0; i++) {
        if (GCFStruct_InitListFV(&lst, 0) != 0) {
            ret = 4;
        } else {
            if (GCFStruct_InitFV(&fv, str_start) != 0) {
                ret = 4;
            } else {
                if (GCFStruct_setFVValueInteger(fv, rg->items[i].start) != 0)
                    ret = 4;
                if (GCFStruct_AppendListFV(lst, fv) != 0) {
                    ret = 4;
                    GCFStruct_FreeFV(fv);
                }
                fv = 0;
            }
            if (GCFStruct_InitFV(&fv, str_end) != 0) {
                ret = 4;
            } else {
                if (GCFStruct_setFVValueInteger(fv, rg->items[i].end) != 0)
                    ret = 4;
                if (GCFStruct_AppendListFV(lst, fv) != 0) {
                    ret = 4;
                    GCFStruct_FreeFV(fv);
                }
                fv = 0;
            }
            if (GCFStruct_InitFV(&fv, str_conf) != 0) {
                ret = 4;
            } else {
                if (GCFStruct_setFVValueInteger(fv, rg->items[i].conf) != 0)
                    ret = 4;
                if (GCFStruct_AppendListFV(lst, fv) != 0) {
                    ret = 4;
                    GCFStruct_FreeFV(fv);
                }
                fv = 0;
            }
            if (GCFStruct_InitListFV(&fv, str_fv) != 0) {
                ret = 4;
            } else {
                if (GDM_AppendFvList(fv, ctx, rg->items[i].fv) != 0)
                    ret = 4;
                if (GCFStruct_AppendListFV(lst, fv) != 0) {
                    ret = 4;
                    GCFStruct_FreeFV(fv);
                }
                fv = 0;
            }
            if (ret != 0) {
                GCFStruct_FreeFV(lst);
            } else if (GCFStruct_AppendListFV(resp, lst) != 0) {
                GCFStruct_FreeFV(lst);
                ret = 4;
            }
            lst = 0;
        }
    }
    }
    return ret;
}
