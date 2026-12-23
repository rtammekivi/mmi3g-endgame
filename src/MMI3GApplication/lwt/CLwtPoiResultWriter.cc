/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN13CLwtListEntryC1EPKct=0x08f1aaf8 strlen=0x0804cc08 */
#include "CLwtPoiResultWriter.h"
#include "CLwtNameListRequest.h"

extern "C" unsigned strlen(const char *text);

extern CLwtEntryDetails *lwtPoiEntryDetails __asm__("d_09a5c298");

int CLwtPoiResultWriter::addEntry(CLwtListReply *reply, const CLwtPoiResultEntry *entry)
{
    int space;
    void *target = reply->reserveEntry(&space);
    if (target) {
        new (target) CLwtListEntry(entry->m_name, 1);
        unsigned short amount;
        int size = 140;
        CLwtEntryDetail **details = lwtPoiEntryDetails->getDetails(&amount);
        for (unsigned short i = 0; i < amount; i++) {
            unsigned length = details[i]->getSize();
            if (length <= space) {
                if (details[i]->writePoi(*entry, target)) {
                    size += length;
                    space -= length;
                }
            } else {
                target = 0;
                size = -1;
                break;
            }
        }
        if (size != -1)
            reply->commitEntry(size);
    }
    return target != 0;
}

CLwtPoiResultEntry *CLwtPoiResultWriter::findPrevious(CLwtPoiResultCursor *cursor, int length)
{
    CLwtPoiResultEntry *entry;
    while ((entry = cursor->getPrevious()) != 0) {
        if (!length || compareLitText(m_text, entry->m_name, length) == 0)
            break;
    }
    return entry;
}

CLwtPoiResultEntry *CLwtPoiResultWriter::findNext(CLwtPoiResultCursor *cursor, int length)
{
    CLwtPoiResultEntry *entry;
    while ((entry = cursor->getNext()) != 0) {
        if (!length || compareLitText(m_text, entry->m_name, length) == 0)
            break;
    }
    return entry;
}

unsigned short CLwtPoiResultWriter::writeList(CLwtPoiResultCursor *cursor, int isBackward)
{
    int length = m_text && *m_text ? strlen(m_text) : 0;
    unsigned short count = 0;
    unsigned remaining = m_maximum;
    CLwtPoiResultEntry *entry;
    m_hasNext = 0;
    m_hasPrevious = 0;
    if (isBackward) {
        for (; remaining && (entry = findPrevious(cursor, length)) != 0 && addEntry(m_reply, entry); remaining--, count++)
            ;
        m_hasPrevious = findPrevious(cursor, length) != 0;
        cursor->moveToFirst();
        findNext(cursor, length);
        m_hasNext = findNext(cursor, length) != 0;
    } else {
        for (; remaining && (entry = findNext(cursor, length)) != 0 && addEntry(m_reply, entry); remaining--, count++)
            ;
        m_hasNext = findNext(cursor, length) != 0;
        cursor->moveToFirst();
        findPrevious(cursor, length);
        m_hasPrevious = findPrevious(cursor, length) != 0;
    }
    return count;
}
