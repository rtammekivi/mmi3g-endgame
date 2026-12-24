/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN13CLwtListEntryC1EPKct=0x08f1aaf8 */
#include "CLwtListReply.h"

struct SLwtLinkedEntry {
    enum { TextSize = 64 };

    char m_text[TextSize];
};

void setEntrySize(char *entry, int size) __asm__("FUN_0938b3ce");
int addListEntry(CLwtListReply *reply, const char *text, unsigned flags) __asm__("FUN_0938b49c");

void *CLwtListReply::reserveEntry(int *space)
{
    char *entry = 0;
    int left = m_space >= (int)sizeof(CLwtListEntry) ? m_space - (int)sizeof(CLwtListEntry) : 0;
    *space = left;
    if (left) {
        if (!m_firstEntry) {
            entry = m_entries;
            m_firstEntry = entry;
        } else {
            setEntrySize(m_entry, m_entrySize);
            entry = m_entry + m_entrySize;
        }
        m_entry = entry;
    }
    return entry;
}

void CLwtListReply::commitEntry(int size)
{
    int rounded = size + 3 & ~3;
    m_amount++;
    m_entrySize = rounded;
    m_space -= rounded;
    m_used += rounded;
}

int addListEntry(CLwtListReply *reply, const char *text, unsigned flags)
{
    int space;
    void *entry = reply->reserveEntry(&space);
    if (entry) {
        new (entry) CLwtListEntry(text, flags);
        reply->commitEntry(sizeof(CLwtListEntry));
    }
    return entry != 0;
}
