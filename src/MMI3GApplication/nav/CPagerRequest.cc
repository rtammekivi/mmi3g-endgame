/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 */
extern "C" void *memcpy(void *target, const void *source, unsigned size);

struct SPagerEntry {
    unsigned short m_0;
    unsigned short m_size;
};

class CPagerRequest {
public:
    void add(const void *entry, unsigned size) __asm__("FUN_0938b4f8");

private:
    int m_0[31];
    int m_124;
    SPagerEntry *m_last;
    int m_lastSize;
    SPagerEntry *m_first;
    SPagerEntry m_entries[1];
};

void CPagerRequest::add(const void *entry, unsigned size)
{
    SPagerEntry *target = m_first;
    if (!target) {
        m_first = m_entries;
        target = m_first;
    } else {
        m_last->m_size = m_lastSize;
        target = (SPagerEntry *)((char *)m_last + m_lastSize);
    }
    if (target)
        memcpy(target, entry, size);
    m_last = target;
    m_lastSize = size;
}

struct SCriterion {
    int m_group;
    int m_4;
    unsigned m_value;
};

int compareCriteria(const SCriterion *first, const SCriterion *second) __asm__("FUN_0938b54c");

int compareCriteria(const SCriterion *first, const SCriterion *second)
{
    int order = 0;
    if (first->m_group == second->m_group) {
        if (first->m_value != second->m_value)
            order = first->m_value >= second->m_value ? 1 : -1;
    } else {
        order = first->m_group >= second->m_group ? 1 : -1;
    }
    return order;
}

const char *nextLinkedEntry(const SPagerEntry *entry) __asm__("FUN_0938a8e2");

const char *nextLinkedEntry(const SPagerEntry *entry)
{
    const char *next = (const char *)entry;
    if (entry->m_size)
        next += entry->m_size;
    else
        next = 0;
    return next;
}
