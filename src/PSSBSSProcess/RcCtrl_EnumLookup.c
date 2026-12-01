/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrlEnum {
    int key;
    int value;
};

int RcCtrl_EnumLookup(int key, int *out, struct RcCtrlEnum *e) __asm__("FUN_08102ae8");

int RcCtrl_EnumLookup(int key, int *out, struct RcCtrlEnum *e)
{
    int ret = 1;
    int i;

    if (out != 0) {
        if (e != 0) {
            *out = 0;
            i = 0;
            while (e[i].value != 0 && ret == 1) {
                if (key == e[i].key) {
                    *out = e[i].value;
                    ret = 0;
                } else
                    i++;
            }
        }
    }
    return ret;
}
