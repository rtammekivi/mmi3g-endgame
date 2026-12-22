/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */
int hbListEquals(const float *left, const float *right, int count) __asm__("FUN_08d67698");

static inline int areValid(const float *left, const float *right)
{
    int hasLeft = left != 0;
    int hasRight = right != 0;
    return hasLeft & hasRight;
}

int hbListEquals(const float *left, const float *right, int count)
{
    int equal = left == right;
    if (!equal && areValid(left, right) && count >= 0) {
        equal = 1;
        while (count-- > 0 && equal)
            equal = left[count] == right[count] ? equal : 0;
    }
    return equal;
}
