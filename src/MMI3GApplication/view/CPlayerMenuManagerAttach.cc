/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

class CPlayerMenuManager;

class CView {
public:
    void attach(CPlayerMenuManager *owner) __asm__("FUN_08186e9c");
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

class CPlayerMenuManager {
public:
    void attachViews() __asm__("FUN_0875119c");

private:
    char m_0[32];
    CViewMap m_32;
    char m_36[56];
    CView m_92;
    char m_96[540];
    CView m_636;
    char m_640[492];
    CView m_1132;
    char m_1136[496];
    CView m_1632;
    char m_1636[516];
    CView m_2152;
    char m_2156[492];
    CView m_2648;
    char m_2652[484];
    CView m_3136;
    char m_3140[500];
    CView m_3640;
    char m_3644[492];
    CView m_4136;
    char m_4140[492];
    CView m_4632;
    char m_4636[492];
    CView m_5128;
    char m_5132[492];
    CView m_5624;
    char m_5628[492];
    CView m_6120;
    char m_6124[520];
    CView m_6644;
    char m_6648[492];
    CView m_7140;
    char m_7144[596];
    CView m_7740;
    char m_7744[560];
    CView m_8304;
    char m_8308[560];
    CView m_8868;
};

void CPlayerMenuManager::attachViews()
{
    m_92.attach(this);
    m_636.attach(this);
    m_1132.attach(this);
    m_1632.attach(this);
    m_2152.attach(this);
    m_2648.attach(this);
    m_3136.attach(this);
    m_3640.attach(this);
    m_4136.attach(this);
    m_4632.attach(this);
    m_5128.attach(this);
    m_5624.attach(this);
    m_6120.attach(this);
    m_6644.attach(this);
    m_7140.attach(this);
    m_7740.attach(this);
    m_8304.attach(this);
    m_8868.attach(this);
    unsigned short id = 0;
    id = m_92.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_92);
    id = m_636.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_636);
    id = m_1132.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_1132);
    id = m_1632.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_1632);
    id = m_2152.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_2152);
    id = m_2648.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_2648);
    id = m_3136.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_3136);
    id = m_3640.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_3640);
    id = m_4136.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_4136);
    id = m_4632.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_4632);
    id = m_5128.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_5128);
    id = m_5624.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_5624);
    id = m_6120.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_6120);
    id = m_6644.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_6644);
    id = m_7140.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_7140);
    id = m_7740.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_7740);
    id = m_8304.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_8304);
    id = m_8868.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_8868);
}
