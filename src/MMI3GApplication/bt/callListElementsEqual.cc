/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

bool callListElementsEqual(const int *left, const int *right, int count) __asm__("FUN_084d3d7c");

inline int isSet(const int *p) { return p != 0; }
bool callListElementsEqual(const int *left, const int *right, int count)
{
    bool equal = left == right;
    if (!equal && isSet(left) & isSet(right) && count >= 0) {
        equal = true;
        while (count-- > 0 && equal) {
            if (left[count] != right[count])
                equal = false;
        }
    }

    return equal;
}
