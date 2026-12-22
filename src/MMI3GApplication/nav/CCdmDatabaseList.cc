/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 */
struct SCdmDatabase {
    int m_values[5];
    int m_index;
};

extern "C" void *memset(void *target, int value, unsigned int size);
extern "C" void *memcpy(void *target, const void *source, unsigned int size);

class CCdmDatabaseList {
public:
    enum { MAX_ENTRIES = 32, KINDS = 3 };

    void clear() __asm__("FUN_08e911c4");
    int getFirst(unsigned int kind, SCdmDatabase *database) __asm__("FUN_08e912bc");
    int getNext(unsigned int kind, SCdmDatabase *database) __asm__("FUN_08e91314");

private:
    struct SEntry {
        int m_values[5];
        unsigned int m_kind;
    };

    SEntry m_entries[MAX_ENTRIES];
    int m_count;
    int m_304;
    int m_counts[KINDS];
};

void CCdmDatabaseList::clear()
{
    memset(m_entries, 0, sizeof(m_entries));
    m_count = 0;
    m_304 = 0;
    for (unsigned int i = 0; i < KINDS; i++)
        m_counts[i] = 0;
}

int CCdmDatabaseList::getFirst(unsigned int kind, SCdmDatabase *database)
{
    if (kind < KINDS) {
        for (int i = 0; i < m_count; i++) {
            if (m_entries[i].m_kind == kind) {
                memcpy(database, &m_entries[i], sizeof(m_entries[i].m_values));
                database->m_index = i;
                return 1;
            }
        }
    }
    return 0;
}

int CCdmDatabaseList::getNext(unsigned int kind, SCdmDatabase *database)
{
    if (kind < KINDS || database->m_index >= 0) {
        for (int i = database->m_index + 1; i < m_count; i++) {
            if (m_entries[i].m_kind == kind) {
                memcpy(database, &m_entries[i], sizeof(m_entries[i].m_values));
                database->m_index = i;
                return 1;
            }
        }
    }
    return 0;
}
