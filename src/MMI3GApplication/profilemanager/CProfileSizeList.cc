/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CProfileSizeListC1Ev=0x08892998 */
#pragma interface

struct CProfileSize {
    unsigned m_number;
    unsigned m_count;
};

class CProfileSizeList {
public:
    CProfileSizeList();

private:
    int m_count;
    int m_capacity;
    CProfileSize *m_items;
    CProfileSize m_default;
};

CProfileSizeList::CProfileSizeList()
    : m_count(0), m_capacity(0), m_items(0), m_default()
{
}
