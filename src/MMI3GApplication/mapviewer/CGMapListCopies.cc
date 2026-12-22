/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _Znaj=0x0807e760 memcpy=0x08049910 _Z10hbListCopyI20CGMapRestrictionItemEvPT_PKS1_i=0x08124630 _Z10hbListCopyI16CGMapTimedObjectEvPT_PKS1_i=0x08d38eb8 _ZN7CHBListI20CGMapRestrictionItemEC1ERKS1_=0x08d299ac _ZN7CHBListI16CGMapTimedObjectEC1ERKS1_=0x08d38f34 _ZN7CHBListI16CGMapTimedObjectEC1Ev=0x08d36288 _ZN7CHBListIdEC1Ei=0x08d36164 _ZN16CGMapListStorageC2Ei=0x0808489c _ZN14CGMapIndexListC1Ei=0x08d36118 */
#include "CHBList.h"

struct CGMapRestrictionItem {
    CGMapRestrictionItem() : m_x(0), m_y(0), m_type(1), m_state(0), m_id(0) {}
    CGMapRestrictionItem(const CGMapRestrictionItem &other) { *this = other; }
    CGMapRestrictionItem &operator=(const CGMapRestrictionItem &other) __asm__("FUN_08d309fc");

    int m_x;
    int m_y;
    int m_type;
    short m_state;
    int m_id;
};

struct CGMapTimedObject {
    CGMapTimedObject() : m_time(0), m_id(0), m_state(0) {}

    long long m_time;
    int m_id;
    int m_state;
};

struct CGMapIndex {
    CGMapIndex() {}

    int m_key;
    int m_value;
};

template <> void hbListCopy(CGMapRestrictionItem *dst, const CGMapRestrictionItem *src, int n);
template <> void hbListCopy(CGMapTimedObject *dst, const CGMapTimedObject *src, int n);

template CHBList<CGMapRestrictionItem>::CHBList(const CHBList<CGMapRestrictionItem> &other);
template CHBList<CGMapTimedObject>::CHBList(const CHBList<CGMapTimedObject> &other);
template CHBList<CGMapTimedObject>::CHBList();
template CHBList<double>::CHBList(int capacity);

class CGMapListStorage {
public:
    CGMapListStorage(int capacity);

protected:
    int m_count;
    int m_capacity;
};

class CGMapIndexList : public CGMapListStorage {
public:
    CGMapIndexList(int capacity);

private:
    CGMapIndex *m_items;
    CGMapIndex m_default;
};

CGMapIndexList::CGMapIndexList(int capacity) : CGMapListStorage(capacity), m_items(new CGMapIndex[m_capacity])
{
}
