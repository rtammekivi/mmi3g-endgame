/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct GdmList {
    void *f0;
};

int GdmRes_Check(void *r) __asm__("FUN_080a80e4");
void GcfGdmList_Set(struct GdmList *l, int head, int f12) __asm__("FUN_0804f2bc");

int GDM_CheckList(struct GdmList *l) __asm__("FUN_0805133c");

int GDM_CheckList(struct GdmList *l)
{
    int ret = 0;
    int r;

    if (l == 0) {
        ret = 7;
    } else {
        r = GdmRes_Check(l->f0);
        if (r != 0) {
            GcfGdmList_Set(l, r, 2);
            ret = 14;
        }
    }
    return ret;
}
