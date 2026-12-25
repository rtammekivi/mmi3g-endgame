/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "../hb/CGHydraContainerServer.h"
#include "atlasHeapObjects.h"

extern const CGTraceInfo elementsInfo __asm__("d_099f4b64");
extern const CGTraceInfo paintOrderInfo __asm__("d_099f4b70");
extern const CGTraceInfo namesInfo __asm__("d_099f4b7c");
extern const char belowCondition[] __asm__("s_099f4820");
extern const char wrongText[] __asm__("s_099f4850");
extern const char elementsCondition[] __asm__("s_099f4868");
extern const char elseText[] __asm__("s_099f4874");
extern const char invalidText[] __asm__("s_099f48c8");
extern const char indexCondition[] __asm__("s_099f48e0");
extern const char calculatedText[] __asm__("s_099f492c");

enum { ContentSize = 184, SectionLimit = 0x100000 };

void CGdbBagContent::setElements(char *data)
{
    CGTraceScope scope(&elementsInfo);
    if (data) {
        int diff = data - reinterpret_cast<char *>(this);
        if (!(diff > ContentSize && diff < SectionLimit))
            CGCHECK(2, &elementsInfo, 114, belowCondition, (wrongText); __asm__ volatile (""); __asm__ volatile (""));
        m_elementOffset = diff;
    } else {
        if (!data)
            CGCHECK(4, &elementsInfo, 119, elementsCondition, (elseText));
        m_elementOffset = 0;
    }
}

void CGdbBagContent::setStrings(char *data)
{
    CGTraceScope scope(&paintOrderInfo);
    if (data) {
        int diff = data - reinterpret_cast<char *>(this);
        if (!(diff > ContentSize && diff < SectionLimit))
            CGCHECK(2, &paintOrderInfo, 133, belowCondition, (invalidText); __asm__ volatile (""); __asm__ volatile (""));
        m_texts.m_paintOrderOffset = diff;
    } else {
        if (!data)
            CGCHECK(4, &paintOrderInfo, 138, indexCondition, (elseText));
        m_texts.m_paintOrderOffset = 0;
    }
}

void CGdbBagContent::setAdditionalNames(char *data)
{
    CGTraceScope scope(&namesInfo);
    if (data) {
        int diff = data - reinterpret_cast<char *>(this);
        if (!(diff > ContentSize && diff < SectionLimit))
            CGCHECK(2, &namesInfo, 152, belowCondition, (calculatedText); __asm__ volatile (""); __asm__ volatile (""));
        m_texts.m_nameOffset = diff;
    } else {
        if (!data)
            CGCHECK(4, &namesInfo, 157, indexCondition, (elseText));
        m_texts.m_paintOrderOffset = 0;
    }
}
