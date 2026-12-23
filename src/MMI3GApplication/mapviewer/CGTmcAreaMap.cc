/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CGTmcAreaC1Ev=0x080bbd60 _ZN14CGTmcAreaEntryC1ERK10CGTmcPlaceRK9CGTmcArea=0x09349f58 _ZN14CGTmcAreaEntryD1Ev=0x09349f78 */
struct CGTmcPlace {
    int m_values[3];
};

struct CGTmcArea {
    CGTmcArea();

    int m_values[4];
};

struct CGTmcAreaEntry {
    CGTmcAreaEntry(const CGTmcPlace &place, const CGTmcArea &area);
    ~CGTmcAreaEntry();

    CGTmcPlace m_place;
    CGTmcArea m_area;
};

class CGTmcAreaMap {
public:
    int remove(const CGTmcPlace &place) __asm__("FUN_0934e454");

private:
    int find(const CGTmcAreaEntry &entry) const __asm__("FUN_0934e334");
    void remove(int first, int last) __asm__("FUN_0934e3dc");
};

int CGTmcAreaMap::remove(const CGTmcPlace &place)
{
    int index = find(CGTmcAreaEntry(place, CGTmcArea()));
    int isFound = index != -1;
    if (isFound)
        remove(index, index);
    return isFound;
}
