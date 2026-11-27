/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CDmsStringListC1Ev=0x080642b0 _ZN14CDmsStringListD1Ev=0x0804d4b0 _ZN15CHBDmsViewEntryC1Ev=0x0832cfb4 _ZN15CHBDmsViewEntryD1Ev=0x0832d01c */
#include "CHBString.h"

struct CDmsStringList {
    CDmsStringList();
    ~CDmsStringList();
    const CHBString &operator[](int i) const __asm__("FUN_0806c590");
    void append(const CHBString &s) __asm__("FUN_08064d54");

    int m_count;
    int m_4[3];
};

struct CHBDmsViewEntry {
    CHBDmsViewEntry();
    ~CHBDmsViewEntry();

    int m_state;
    CHBString m_table;
};

struct CHBDmsViewEntryList {
    CHBDmsViewEntry &operator[](int i) __asm__("FUN_08f5cdd4");
};

class CHBDmsSqlViewBase {
public:
    virtual void vf0();
};

class CHBDmsSqlClientView : public CHBDmsSqlViewBase {
public:
    void update(const CHBDmsViewEntry &entry, int force) __asm__("FUN_08f5e1f8");
};

class CHBDmsSqlViewQueue;

class CHBDmsSqlProxy {
public:
    void attach(unsigned event, CHBDmsSqlViewQueue *owner) __asm__("FUN_08f5f258");
    void subscribe(const CDmsStringList &tables) __asm__("FUN_08f5ff88");
};

class CHBDmsSqlViewList {
public:
    CHBDmsSqlViewBase *&operator[](int index) __asm__("FUN_0805f3e4");
    void append(CHBDmsSqlViewBase *const &value) __asm__("FUN_0805f580");

    int m_count;
};

class CHBDmsSqlViewQueue {
public:
    void add(const CDmsStringList &tables, CHBDmsSqlClientView *client) __asm__("FUN_08f5d400");
    void process(CHBDmsSqlClientView *client) __asm__("FUN_08f5d0a8");

private:
    int find(const CHBString &table) __asm__("FUN_08f5ce0c");
    void insert(const CHBDmsViewEntry &entry) __asm__("FUN_08f5d310");

    char m_0[24];
    CHBDmsSqlProxy *m_proxy;
    CHBDmsSqlViewList m_views;
    char m_32[12];
    CHBDmsViewEntryList m_entries;
    char m_48[16];
    int m_attached;
};

void CHBDmsSqlViewQueue::process(CHBDmsSqlClientView *client)
{
    CHBDmsSqlViewList *views = &m_views;
    int i;
    for (i = 0; i < m_views.m_count; i++)
        if ((*views)[i] == client)
            break;
    if (i >= m_views.m_count)
        views->append(client);
}

void CHBDmsSqlViewQueue::add(const CDmsStringList &tables, CHBDmsSqlClientView *client)
{
    if (!m_proxy)
        return;
    bool requested = false;
    bool ready = false;
    bool pending = false;
    int index = 0;
    CDmsStringList missing;
    if (m_proxy && !m_attached) {
        m_proxy->attach(0xc0000000, this);
        m_attached = 1;
    }
    for (int i = 0; i < tables.m_count; i++) {
        int found = find(tables[i]);
        if (found < 0) {
            CHBDmsViewEntry entry;
            entry.m_table = tables[i];
            entry.m_state = 5;
            pending = true;
            insert(entry);
            requested = true;
            missing.append(tables[i]);
        } else if (client) {
            if (m_entries[found].m_state != 5) {
                index = found;
                ready = true;
            } else {
                pending = true;
            }
        }
    }
    if (!pending && ready && client)
        client->update(m_entries[index], 0);
    if (requested)
        m_proxy->subscribe(missing);
}
