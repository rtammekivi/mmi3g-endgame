/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17CScoutRouteCursorC1Ev=0x08ecdc58 _ZN17CScoutRouteCursorD1Ev=0x08eccc4c */
class CScoutLink;

struct CScoutNode {
    int m_header[17];
    CScoutLink *m_links[2];
};

struct CScoutEntry {
    short m_node;
    int m_flags;
    int m_state;

    void setType(const CScoutNode *node) __asm__("FUN_0823c904");
    int getState() __asm__("FUN_0823cf7c");
};

struct CScoutSettings {
    int m_values[2];
    short m_value;
    short m_isDisabled;
    int m_mode;
};

extern const char s_linkFile[] __asm__("s_094271a4");
extern CScoutSettings *scoutSettings __asm__("d_09c452c4");

void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");

class CScoutRouteCursor {
public:
    CScoutRouteCursor();
    ~CScoutRouteCursor();
    int getPosition() __asm__("FUN_08eccd98");
    int getMask() __asm__("FUN_08ecd548");
    CScoutLink *getLast() __asm__("FUN_08ecd180");
    CScoutLink *getPrevious() __asm__("FUN_08ecd33c");

private:
    int m_values[222];
};

inline int isInside(int position, int start, int index)
{
    return (index >= 0) & (position >= start);
}

class CScoutWayStack {
public:
    int find(short *node, int *flags, short index) __asm__("FUN_0823cfb4");
    bool isLinked(const short *node) __asm__("FUN_0823d0c4");
    void advance() __asm__("FUN_0823d11c");
    void findLast(CScoutNode **node, int *index, int mask) __asm__("FUN_0823d27c");
    CScoutNode *getNode(short node) __asm__("FUN_0823ce68");
    int countActive() __asm__("FUN_0823d04c");
    int trimToRoute() __asm__("FUN_0823d2dc");
    void apply(int flags) __asm__("FUN_0823cc24");

private:
    int m_header[24];
    CScoutLink *m_link;
    CScoutEntry m_entries[8];
    short m_count;
    short m_start;
    short m_end;
};

int CScoutWayStack::find(short *node, int *flags, short index)
{
    short found = 0;
    for (int i = (short)(m_start + 1); i < m_end && i < m_count; i = (short)(i + 1)) {
        if (m_entries[i].getState() == 1) {
            if (found == index) {
                *node = m_entries[i].m_node;
                *flags = m_entries[i].m_flags;
                return 1;
            }
            found++;
        }
    }
    return 0;
}

bool CScoutWayStack::isLinked(const short *node)
{
    CScoutNode *found = getNode(*node);
    if (found) {
        for (short i = 0; i <= 1 && found->m_links[i]; i++) {
            if (found->m_links[i] == m_link)
                return true;
        }
    }
    return false;
}

void CScoutWayStack::advance()
{
    m_end++;
    while (m_end < m_count) {
        if (m_entries[m_end].getState() != 2) {
            m_end++;
        } else {
            if (!isLinked(&m_entries[m_end].m_node))
                break;
            apply(m_entries[m_end].m_flags);
            m_end++;
        }
    }
}

void CScoutWayStack::findLast(CScoutNode **node, int *index, int mask)
{
    for (; *index >= 0; --*index) {
        if (m_entries[*index].m_flags & mask) {
            *node = getNode(m_entries[*index].m_node);
            if (*node)
                break;
        }
    }
}

int CScoutWayStack::countActive()
{
    if (scoutSettings->m_isDisabled)
        return 0;
    short count = 0;
    for (int i = (short)(m_start + 1); i < m_end; i = (short)(i + 1)) {
        if (m_entries[i].getState() == 1)
            count++;
    }
    return count;
}

int CScoutWayStack::trimToRoute()
{
    if (scoutSettings->m_mode == 2) {
        CScoutRouteCursor cursor;
        int start = cursor.getPosition();
        int mask = cursor.getMask();
        CScoutLink *link = cursor.getLast();
        int position = cursor.getPosition();
        int index = m_count - 1;
        CScoutNode *node;
        findLast(&node, &index, mask);
        while (isInside(position, start, index)) {
            m_entries[index].setType(node);
            bool isPassed = true;
            switch (m_entries[index].getState()) {
            case 0:
            case 1:
            case 3:
                break;
            case 2:
                isPassed = false;
                for (short i = 0; i <= 1 && node->m_links[i]; i++) {
                    if (node->m_links[i] == link) {
                        m_count = index;
                        isPassed = true;
                        break;
                    }
                }
                break;
            default:
                assertFailed(0, s_linkFile, 222);
                break;
            }
            if (isPassed) {
                index--;
                findLast(&node, &index, mask);
            } else {
                position--;
                link = cursor.getPrevious();
            }
        }
    }
    return 1;
}
