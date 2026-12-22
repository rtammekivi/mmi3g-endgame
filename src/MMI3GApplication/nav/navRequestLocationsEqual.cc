/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct CNavRequestLocation {
    int operator==(const CNavRequestLocation &other) const __asm__("FUN_0833b7dc");
    int m_0[92];
};

int hbListEquals(const CNavRequestLocation *left, const CNavRequestLocation *right, int count) __asm__("FUN_080ff308");

static inline int areValid(const CNavRequestLocation *left, const CNavRequestLocation *right)
{
    int hasLeft = left != 0;
    int hasRight = right != 0;
    return hasLeft & hasRight;
}

int hbListEquals(const CNavRequestLocation *left, const CNavRequestLocation *right, int count)
{
    int equal = left == right;
    if (!equal && areValid(left, right) && count >= 0) {
        equal = 1;
        while (count-- > 0 && equal)
            equal = left[count] == right[count] ? equal : 0;
    }
    return equal;
}
