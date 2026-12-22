/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct CNavSegmentID {
    int operator==(const CNavSegmentID &other) const __asm__("FUN_085cc4c4");
    int m_0[4];
};

int hbListEquals(const CNavSegmentID *left, const CNavSegmentID *right, int count) __asm__("FUN_085cca7c");

static inline int areValid(const CNavSegmentID *left, const CNavSegmentID *right)
{
    int hasLeft = left != 0;
    int hasRight = right != 0;
    return hasLeft & hasRight;
}

int hbListEquals(const CNavSegmentID *left, const CNavSegmentID *right, int count)
{
    int equal = left == right;
    if (!equal && areValid(left, right) && count >= 0) {
        equal = 1;
        while (count-- > 0 && equal)
            equal = left[count] == right[count] ? equal : 0;
    }
    return equal;
}
