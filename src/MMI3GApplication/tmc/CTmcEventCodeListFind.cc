/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CTmcEventCodeList {
public:
    int index(const unsigned &code) const __asm__("FUN_080dd9b4");

private:
    int find(const unsigned &code) const __asm__("FUN_080dd974");
    const unsigned &at(int index) const __asm__("FUN_080d3950");

    int m_count;
};

inline int compareCodes(const unsigned &left, const unsigned &right)
{
    if (left > right)
        return 1;
    if (right > left)
        return -1;
    return 0;
}

int CTmcEventCodeList::index(const unsigned &code) const
{
    int position = find(code);
    if (position >= m_count || compareCodes(at(position), code) != 0)
        position = -1;
    return position;
}
