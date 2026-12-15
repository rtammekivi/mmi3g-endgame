/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct GdmValues {
    int *v;
    int n;
};

int GCFStruct_InitListFV(void **list, const char *name);
int GCFStruct_AppendIntListFV(void *list, int value);
int GCFStruct_AppendIdentListFV(void *list, const char *value);
int GCFStruct_AppendStringListFV(void *list, const char *value);
int GCFStruct_AppendListFV(void *list, void *fv);
int GCFStruct_FreeFV(void *fv);
void internStarRec_PAL_free(void *p);
int GdmDict_GetEntry(void *dict, int idx) __asm__("FUN_08053b08");
int GdmDict_GetType(void *dict, int entry) __asm__("FUN_08053944");
const char *GdmDict_GetEnumName(void *dict, int entry, int value) __asm__("FUN_080538f4");
int GDM_ToUtf8(char **out, const void *in) __asm__("FUN_08051464");
int GDM_AppendRanges(void *resp, void *ctx, void *rg) __asm__("FUN_080519c4");

extern const char str_false[] __asm__("s_0811c2ec");
extern const char str_true[] __asm__("s_0811c2f4");

int GDM_AppendValues(void *list, void *dict, int idx, struct GdmValues *vals) __asm__("FUN_08051b9c");

int GDM_AppendValues(void *list, void *dict, int idx, struct GdmValues *vals)
{
    int ret = 0;
    char *str = 0;
    void *sub = 0;
    int i;
    int entry;
    const char *name;

    if (list == 0 || dict == 0) {
        ret = 2;
    } else if (vals != 0) {
        for (i = 0; i < vals->n && ret == 0;) {
            entry = GdmDict_GetEntry(dict, idx);
            if (entry == -1) {
                ret = 5;
                continue;
            }
            switch (GdmDict_GetType(dict, entry)) {
            case 0:
            case 4:
            case 7:
                ret = 5;
                break;
            case 1:
                if (GCFStruct_AppendIntListFV(list, vals->v[i]) != 0)
                    ret = 4;
                break;
            case 2:
                if (vals->v[i] == 0) {
                    if (GCFStruct_AppendIdentListFV(list, str_false) != 0)
                        ret = 4;
                } else if (GCFStruct_AppendIdentListFV(list, str_true) != 0) {
                    ret = 4;
                }
                break;
            case 3:
                name = GdmDict_GetEnumName(dict, entry, vals->v[i]);
                if (name == 0)
                    ret = 5;
                else if (GCFStruct_AppendIdentListFV(list, name) != 0)
                    ret = 4;
                break;
            case 5:
                if (GDM_ToUtf8(&str, *(void **)vals->v[i]) != 0)
                    ret = 3;
                else if (GCFStruct_AppendStringListFV(list, str) != 0)
                    ret = 4;
                if (str != 0) {
                    internStarRec_PAL_free(str);
                    str = 0;
                }
                break;
            case 6:
                if (GCFStruct_InitListFV(&sub, 0) != 0) {
                    ret = 4;
                } else {
                    if (GDM_AppendRanges(sub, dict, (void *)vals->v[i]) != 0)
                        ret = 4;
                    if (GCFStruct_AppendListFV(list, sub) != 0) {
                        ret = 4;
                        GCFStruct_FreeFV(sub);
                    }
                    sub = 0;
                }
                break;
            case 8:
                if (GCFStruct_InitListFV(&sub, 0) != 0) {
                    ret = 4;
                } else {
                    if (GDM_AppendValues(sub, dict, entry, (struct GdmValues *)vals->v[i]) != 0)
                        ret = 4;
                    if (GCFStruct_AppendListFV(list, sub) != 0) {
                        ret = 4;
                        GCFStruct_FreeFV(sub);
                    }
                    sub = 0;
                }
                break;
            default:
                ret = 5;
                break;
            }
            i++;
        }
    }
    return ret;
}
