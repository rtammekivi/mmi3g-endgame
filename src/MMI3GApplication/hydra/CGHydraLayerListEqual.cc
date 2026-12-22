/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop */
class CGLayerInfo;

int hbListEqual(const CGLayerInfo *a, const CGLayerInfo *b, int n) __asm__("FUN_08c87d2c");

int hbListEqual(const CGLayerInfo *a, const CGLayerInfo *b, int n)
{
    int isEqual = a == b;
    if (!isEqual) {
        int areValid = (a != 0) & (b != 0);
        if (areValid) {
            if (n >= 0) {
                isEqual = 1;
                while (isEqual && n-- > 0)
                    isEqual = 0;
            }
        }
    }
    return isEqual;
}
