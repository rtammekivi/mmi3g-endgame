/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/lwt */
/* asmtree-syms: _ZN13CLwtListEntryC1EPKct=0x08f1aaf8 */
#include "CLwtNameListRequest.h"

inline void *operator new(unsigned, void *place)
{
    return place;
}

static inline int flagOf(int value)
{
    if (value)
        return 1;
    return 0;
}

void *CLwtNameListRequest::writeEntry(CLwtListReply *reply, SLwtNameResult *result, int isSelectable, int isFinal)
{
    int space;
    void *target = reply->reserveEntry(&space);
    if (target) {
        ::new (target) CLwtListEntry(result->m_name, flagOf(isSelectable));
        result->m_376[0] = isFinal;
        unsigned short amount;
        int size = 140;
        CLwtEntryDetail **details = m_details.getDetails(&amount);
        for (unsigned short i = 0; i < amount; i++) {
            unsigned length = details[i]->getSize();
            if (length <= space) {
                if (details[i]->write(*result, target)) {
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
    return target;
}
