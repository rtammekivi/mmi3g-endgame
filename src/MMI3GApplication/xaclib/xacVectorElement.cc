/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rtti -fno-optimize-sibling-calls */

#include "xacVectors.h"
#include "xacTrace.h"

extern const char s_iteratorSource[] __asm__("s_094325bc");
#define XAC_SOURCE_FILE s_iteratorSource

typedef struct {
    unsigned short m_kind;
    int m_offset;
    unsigned m_box[4];
    unsigned short m_data;
} SXacVectorElement;

int xacReadElement(const char *block, const char *data, SXacVectorElement *element) __asm__("FUN_08270da0");

#define XAC_PAIR(p) (XAC_BE16(*(const short *)(p)) << 16 | XAC_BE16(*(const short *)((p) + 2)))

int xacReadElement(const char *block, const char *data, SXacVectorElement *element)
{
    bool isIndexed;
    unsigned offset;

    {
        int even = !((unsigned)data & 1);
        if (!even)
            xacAssertFailed(0, XAC_SOURCE_FILE, 153);
    }
    isIndexed = 0;
    if (XAC_BE16(((SXacVectorBlock *)block)->m_version) > 4)
        isIndexed = ((SXacVectorBlock *)block)->m_index != 0;
    element->m_kind = (unsigned char)XAC_BE16(*(const short *)data);
    offset = XAC_BE16(*(const short *)(data + 2));
    if (isIndexed && offset)
        element->m_offset = data - block + offset;
    else
        element->m_offset = offset;
    if (!((unsigned)data & 3)) {
        element->m_box[0] = XAC_BE32(*(const unsigned *)(data + 4));
        element->m_box[1] = XAC_BE32(*(const unsigned *)(data + 8));
        element->m_box[2] = XAC_BE32(*(const unsigned *)(data + 12));
        element->m_box[3] = XAC_BE32(*(const unsigned *)(data + 16));
    } else {
        element->m_box[0] = XAC_PAIR(data + 4);
        element->m_box[1] = XAC_PAIR(data + 8);
        element->m_box[2] = XAC_PAIR(data + 12);
        element->m_box[3] = XAC_PAIR(data + 16);
    }
    if (isIndexed) {
        element->m_data = XAC_BE16(*(const short *)(data + 20));
        return 22;
    }
    element->m_data = data - block + 20;
    return 20;
}
