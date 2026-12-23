/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "../hb/CGHydraContainerServer.h"
#include "atlasHeapObjects.h"

extern const CGTraceInfo textInfo __asm__("d_099f4b88");
extern const CGTraceInfo namingsInfo __asm__("d_099f4b94");
extern const CGTraceInfo indexInfo __asm__("d_099f4ba0");
extern const char belowCondition[] __asm__("s_099f4820");
extern const char upToCondition[] __asm__("s_099f49a0");
extern const char calculatedText[] __asm__("s_099f492c");

enum { ContentSize = 184, SectionLimit = 0x100000 };

void CGdbBagContent::setText(char *data)
{
    CGTraceScope scope(&textInfo);
    if (data) {
        int diff = data - reinterpret_cast<char *>(this);
        if (!(diff > ContentSize && diff < SectionLimit))
            CGCHECK(2, &textInfo, 171, belowCondition, (calculatedText));
        m_texts.m_textOffset = diff;
    } else {
        m_texts.m_textOffset = 0;
    }
}

void CGdbBagContent::setSections(char *data, int count)
{
    CGTraceScope scope(&namingsInfo);
    if (data) {
        int diff = data - reinterpret_cast<char *>(this);
        if (!(diff > ContentSize && diff <= SectionLimit))
            CGCHECK(2, &namingsInfo, 190, upToCondition, (calculatedText));
        m_texts.m_namingOffset = diff;
        m_namingCount = count;
    } else {
        m_texts.m_namingOffset = 0;
        m_namingCount = 0;
    }
}

void CGdbBagContent::setEnd(char *data)
{
    CGTraceScope scope(&indexInfo);
    if (data) {
        int diff = data - reinterpret_cast<char *>(this);
        if (!(diff > ContentSize && diff <= SectionLimit))
            CGCHECK(2, &indexInfo, 211, upToCondition, (calculatedText));
        m_texts.m_indexOffset = diff;
    } else {
        m_texts.m_indexOffset = 0;
    }
}
