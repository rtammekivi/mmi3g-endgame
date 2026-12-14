/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 */

class CAudioListener;

struct CListenerNode {
    CAudioListener *m_listener;
    CListenerNode *m_next;
};

struct CListenerEntry {
    int m_src;
    int m_sink;
    CListenerNode *m_listeners;
    CListenerEntry *m_next;
};

class CListenerRegistry {
public:
    void clear() __asm__("FUN_08389594");
    CListenerEntry *lookup(CListenerEntry *e, int src, int sink) __asm__("FUN_08389608");
    void add(CAudioListener *l, int src, int sink) __asm__("FUN_08389630");
    void remove(CAudioListener *l) __asm__("FUN_083896b4");
    CListenerNode *find(int src, int sink) __asm__("FUN_08389730");

private:
    CListenerEntry *m_buckets[64];
};

void CListenerRegistry::clear()
{
    for (unsigned i = 0; i < 64; i++) {
        CListenerEntry *e = m_buckets[i];
        m_buckets[i] = 0;
        while (e) {
            CListenerEntry *cur = e;
            e = e->m_next;
            while (cur->m_listeners) {
                CListenerNode *n = cur->m_listeners;
                cur->m_listeners = n->m_next;
                delete n;
            }
            delete cur;
        }
    }
}

CListenerEntry *CListenerRegistry::lookup(CListenerEntry *e, int src, int sink)
{
    for (; e; e = e->m_next)
        if (e->m_src == src && e->m_sink == sink)
            return e;
    return 0;
}

void CListenerRegistry::add(CAudioListener *l, int src, int sink)
{
    CListenerEntry **b = &m_buckets[(src & 31) | ((sink & 1) << 5)];
    CListenerEntry *e = lookup(*b, src, sink);
    if (!e) {
        e = new CListenerEntry;
        e->m_src = src;
        e->m_sink = sink;
        e->m_listeners = 0;
        e->m_next = *b;
        *b = e;
    }
    CListenerNode *n;
    for (n = e->m_listeners; n; n = n->m_next)
        if (n->m_listener == l)
            return;
    n = new CListenerNode;
    n->m_listener = l;
    n->m_next = e->m_listeners;
    e->m_listeners = n;
}

void CListenerRegistry::remove(CAudioListener *l)
{
    for (unsigned i = 0; i < 64; i++) {
        for (CListenerEntry *e = m_buckets[i]; e; e = e->m_next) {
            CListenerNode *n = e->m_listeners;
            if (n) {
                CListenerNode *head = 0;
                CListenerNode **tail = &head;
                do {
                    CListenerNode *cur = n;
                    n = n->m_next;
                    if (cur->m_listener == l) {
                        delete cur;
                    } else {
                        cur->m_next = *tail;
                        *tail = cur;
                        tail = &cur->m_next;
                    }
                } while (n);
                e->m_listeners = head;
            }
        }
    }
}

CListenerNode *CListenerRegistry::find(int src, int sink)
{
    for (CListenerEntry *e = lookup(m_buckets[(src & 31) | ((sink & 1) << 5)], src, sink); e; e = e->m_next)
        if (e->m_src == src && e->m_sink == sink)
            return e->m_listeners;
    return 0;
}
