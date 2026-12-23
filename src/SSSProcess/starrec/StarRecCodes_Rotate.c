/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void StarRecCodes_Rotate(short *codes, int lo, int mid, int hi) __asm__("FUN_0810180c");

void StarRecCodes_Rotate(short *codes, int lo, int mid, int hi)
{
    short tmp[64];
    int left;
    int right;

    while (lo < mid && mid < hi) {
        left = mid - lo;
        right = hi - mid;
        if (left < right) {
            if (left <= 64) {
                StarRec_PAL_memmove(tmp, codes + lo, left * 2);
                StarRec_PAL_memmove(codes + lo, codes + mid, right * 2);
                StarRec_PAL_memmove(codes + hi - left, tmp, left * 2);
                mid = hi;
            } else {
                StarRecCodes_Swap(codes, lo, hi - left, left);
                hi -= left;
            }
        } else {
            if (right <= 64) {
                StarRec_PAL_memmove(tmp, codes + mid, right * 2);
                StarRec_PAL_memmove(codes + lo + right, codes + lo, left * 2);
                StarRec_PAL_memmove(codes + lo, tmp, right * 2);
                mid = hi;
            } else {
                StarRecCodes_Swap(codes, lo, mid, right);
                lo += right;
            }
        }
    }
}
