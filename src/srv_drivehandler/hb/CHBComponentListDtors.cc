/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CHBComponentD1Ev=0x08043e14 _ZN22CHBComponentSortedListD2Ev=0x08043e7c _ZN16CHBComponentListD1Ev=0x08043e94 */
struct CHBComponent {
    ~CHBComponent();
    int m_0[2];
};

CHBComponent::~CHBComponent()
{
}

struct CHBComponentSortedList {
    ~CHBComponentSortedList();
};

struct CHBComponentList : CHBComponentSortedList {
    ~CHBComponentList();
};

CHBComponentList::~CHBComponentList()
{
}
