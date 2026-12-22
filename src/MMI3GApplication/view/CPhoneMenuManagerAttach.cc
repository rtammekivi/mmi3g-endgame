/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

class CPhoneMenuManager;

class CView {
public:
    void attach(CPhoneMenuManager *owner) __asm__("FUN_08186e9c");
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

class CPhoneMenuManager {
public:
    void attachViews() __asm__("FUN_0876660c");

private:
    char m_0[32];
    CViewMap m_32;
    char m_36[56];
    CView m_92;
    char m_96[536];
    CView m_632;
    char m_636[520];
    CView m_1156;
    char m_1160[704];
    CView m_1864;
    char m_1868[444];
    CView m_2312;
    char m_2316[564];
    CView m_2880;
    char m_2884[540];
    CView m_3424;
    char m_3428[516];
    CView m_3944;
    char m_3948[468];
    CView m_4416;
    char m_4420[500];
    CView m_4920;
    char m_4924[616];
    CView m_5540;
    char m_5544[592];
    CView m_6136;
    char m_6140[476];
    CView m_6616;
    char m_6620[732];
    CView m_7352;
    char m_7356[676];
    CView m_8032;
    char m_8036[692];
    CView m_8728;
    char m_8732[668];
    CView m_9400;
    char m_9404[492];
    CView m_9896;
    char m_9900[564];
    CView m_10464;
};

void CPhoneMenuManager::attachViews()
{
    m_92.attach(this);
    m_632.attach(this);
    m_1156.attach(this);
    m_1864.attach(this);
    m_2312.attach(this);
    m_2880.attach(this);
    m_3424.attach(this);
    m_3944.attach(this);
    m_4416.attach(this);
    m_4920.attach(this);
    m_5540.attach(this);
    m_6136.attach(this);
    m_6616.attach(this);
    m_7352.attach(this);
    m_8032.attach(this);
    m_8728.attach(this);
    m_9400.attach(this);
    m_9896.attach(this);
    m_10464.attach(this);
    unsigned short id = 0;
    id = m_92.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_92);
    id = m_632.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_632);
    id = m_1156.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_1156);
    id = m_1864.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_1864);
    id = m_2312.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_2312);
    id = m_2880.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_2880);
    id = m_3424.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_3424);
    id = m_3944.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_3944);
    id = m_4416.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_4416);
    id = m_4920.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_4920);
    id = m_5540.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_5540);
    id = m_6136.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_6136);
    id = m_6616.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_6616);
    id = m_7352.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_7352);
    id = m_8032.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_8032);
    id = m_8728.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_8728);
    id = m_9400.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_9400);
    id = m_9896.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_9896);
    id = m_10464.id();
    if (m_32.find(id) != -1)
        m_32.remove(id);
    m_32.insert(id, &m_10464);
}
