/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

class CNavigationMenuManager;

class CView {
public:
    void attach(CNavigationMenuManager *owner) __asm__("FUN_08186e9c");
    unsigned short id() const __asm__("FUN_08186e88");

private:
    int m_0;
};

class CViewMap {
public:
    int find(const unsigned short &id) const __asm__("FUN_081abe88");
    int remove(const unsigned short &id) __asm__("FUN_081abf60");
    void insert(const unsigned short &id, CView *const &view) __asm__("FUN_081ac20c");

private:
    int m_0;
};

class CNavigationMenuManager {
public:
    void attachViews() __asm__("FUN_08754f6c");

private:
    char m_0[32];
    CViewMap m_32;
    char m_36[56];
    CView m_92;
    char m_96[512];
    CView m_608;
    char m_612[540];
    CView m_1152;
    char m_1156[540];
    CView m_1696;
    char m_1700[492];
    CView m_2192;
    char m_2196[580];
    CView m_2776;
    char m_2780[468];
    CView m_3248;
    char m_3252[444];
    CView m_3696;
    char m_3700[444];
    CView m_4144;
    char m_4148[512];
    CView m_4660;
    char m_4664[488];
    CView m_5152;
    char m_5156[444];
    CView m_5600;
    char m_5604[604];
    CView m_6208;
    char m_6212[580];
    CView m_6792;
    char m_6796[512];
    CView m_7308;
    char m_7312[512];
    CView m_7824;
    char m_7828[512];
    CView m_8340;
    char m_8344[444];
    CView m_8788;
    char m_8792[444];
    CView m_9236;
};

void CNavigationMenuManager::attachViews()
{
    m_92.attach(this);
    m_608.attach(this);
    m_1152.attach(this);
    m_1696.attach(this);
    m_2192.attach(this);
    m_2776.attach(this);
    m_3248.attach(this);
    m_3696.attach(this);
    m_4144.attach(this);
    m_4660.attach(this);
    m_5152.attach(this);
    m_5600.attach(this);
    m_6208.attach(this);
    m_6792.attach(this);
    m_7308.attach(this);
    m_7824.attach(this);
    m_8340.attach(this);
    m_8788.attach(this);
    m_9236.attach(this);
    unsigned short id = 0;
    id = m_92.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_92);
    id = m_608.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_608);
    id = m_1152.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_1152);
    id = m_1696.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_1696);
    id = m_2192.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_2192);
    id = m_2776.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_2776);
    id = m_3248.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_3248);
    id = m_3696.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_3696);
    id = m_4144.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_4144);
    id = m_4660.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_4660);
    id = m_5152.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_5152);
    id = m_5600.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_5600);
    id = m_6208.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_6208);
    id = m_6792.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_6792);
    id = m_7308.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_7308);
    id = m_7824.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_7824);
    id = m_8340.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_8340);
    id = m_8788.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_8788);
    id = m_9236.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_9236);
}
