/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN14CGMapListLinksC1Ev=0x08d35fc8 _ZN17CGMapListCountersC1Ev=0x08d35fe8 _ZN13CGMapListBaseC2Ei=0x0808489c _ZN13CGMapListItemC1Ev=0x081b030c _ZN13CGMapItemListC1Ei=0x08d361a8 _Znaj=0x0807e760 */

class CGMapListItem {
public:
    CGMapListItem();
    ~CGMapListItem();

private:
    int m_item[5];
};

class CGMapListLinks {
public:
    CGMapListLinks();

private:
    int m_links[4];
};

class CGMapListCounters {
public:
    CGMapListCounters();

private:
    int m_first;
    int m_last;
    int m_count;
    CGMapListLinks m_links;
};

CGMapListCounters::CGMapListCounters() : m_first(0), m_last(0), m_count(0)
{
}

class CGMapListBase {
public:
    CGMapListBase(int capacity);

protected:
    int m_count;
    int m_capacity;
};

class CGMapItemList : public CGMapListBase {
public:
    CGMapItemList(int capacity);

private:
    CGMapListItem *m_items;
    CGMapListItem m_default;
};

CGMapItemList::CGMapItemList(int capacity) : CGMapListBase(capacity), m_items(new CGMapListItem[m_capacity])
{
}
