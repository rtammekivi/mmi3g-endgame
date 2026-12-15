/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int GCFStruct_InitListFV(void **list, const char *name);
int GCFStruct_AppendIntFV(void *resp, const char *name, int value);
int GCFStruct_AppendIdentFV(void *resp, const char *name, const char *value);
int GCFStruct_AppendStringFV(void *resp, const char *name, const char *value);
int GCFStruct_AppendFV(void *resp, void *fv);
int GCFStruct_FreeFV(void *fv);
void internStarRec_PAL_free(void *p);
int GdmDict_GetType(void *dict, int entry) __asm__("FUN_08053944");
const char *GdmDict_GetEnumName(void *dict, int entry, int value) __asm__("FUN_080538f4");
int GDM_ToUtf8(char **out, const void *in) __asm__("FUN_08051464");
int GDM_AppendRanges(void *resp, void *ctx, void *rg) __asm__("FUN_080519c4");
int GDM_AppendValues(void *list, void *dict, int idx, void *vals) __asm__("FUN_08051b9c");

extern const char str_false[] __asm__("s_0811c2ec");
extern const char str_true[] __asm__("s_0811c2f4");

int GDM_AppendField(void *resp, void *dict, int entry, int *val, const char *name) __asm__("FUN_08051d98");

int GDM_AppendField(void *resp, void *dict, int entry, int *val, const char *name)
{
    int ret = 0;
    char *str = 0;
    void *sub = 0;
    const char *s;

    if (resp == 0 || dict == 0 || entry < 0 || val == 0 || name == 0) {
        ret = 2;
    } else {
    switch (GdmDict_GetType(dict, entry)) {
    case 0:
        ret = 5;
        break;
    case 1:
        if (GCFStruct_AppendIntFV(resp, name, *val) != 0)
            ret = 4;
        break;
    case 2:
        if (*val == 0) {
            if (GCFStruct_AppendIdentFV(resp, name, str_false) != 0)
                ret = 4;
        } else if (GCFStruct_AppendIdentFV(resp, name, str_true) != 0) {
            ret = 4;
        }
        break;
    case 3:
        s = GdmDict_GetEnumName(dict, entry, *val);
        if (s == 0)
            ret = 5;
        else if (GCFStruct_AppendIdentFV(resp, name, s) != 0)
            ret = 4;
        break;
    case 5:
        if (GDM_ToUtf8(&str, *(void **)*val) != 0)
            ret = 3;
        else if (GCFStruct_AppendStringFV(resp, name, str) != 0)
            ret = 4;
        if (str != 0) {
            internStarRec_PAL_free(str);
            str = 0;
        }
        break;
    case 6:
        if (GCFStruct_InitListFV(&sub, name) != 0) {
            ret = 4;
        } else {
            if (GDM_AppendRanges(sub, dict, (void *)*val) != 0)
                ret = 4;
            if (GCFStruct_AppendFV(resp, sub) != 0) {
                ret = 4;
                GCFStruct_FreeFV(sub);
            }
            sub = 0;
        }
        break;
    case 8:
        if (GCFStruct_InitListFV(&sub, name) != 0) {
            ret = 4;
        } else {
            if (GDM_AppendValues(sub, dict, entry, (void *)*val) != 0)
                ret = 4;
            if (GCFStruct_AppendFV(resp, sub) != 0) {
                ret = 4;
                GCFStruct_FreeFV(sub);
            }
            sub = 0;
        }
        break;
    default:
        ret = 6;
        break;
    }
    }
    return ret;
}
