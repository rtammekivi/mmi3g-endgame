/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 _ZN14CGSignPostItemC1Ev=0x08336d40 _ZN14CGSignPostItemD1Ev=0x08336d20 */
#include "CGSignPostParser.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo __asm__("d_09cd8d50");
extern const char parseFormat[] __asm__("s_0948ac94");
extern const char pairFormat[] __asm__("s_0948acc8");
extern const char addItemFormat[] __asm__("s_0948acd4");
extern const char newItemFormat[] __asm__("s_0948ad0c");
extern const char addElementFormat[] __asm__("s_0948ad28");
extern const char lineFormat[] __asm__("s_0948ad4c");
extern const char addLastItemFormat[] __asm__("s_0948ad50");

void CGSignPostParser::parse(const CGSignPostPairList &pairs)
{
    CHBTrace trace(&traceInfo);
    clear();
    int count = pairs.count();
    CHBString text;
    CHBString line;
    trace.info(parseFormat, pairs.count());
    CGSignPostItem item;
    for (int i = 0; i < count; i++) {
        line.format(pairFormat, i, pairs[i].toString().c_str());
        if (pairs[i].m_type == SPET_STREETNAME || pairs[i].m_type == SPET_NORMALINFO ||
            pairs[i].m_type == SPET_EXITNUMBER) {
            if (!item.isEmpty()) {
                text.format(addItemFormat, m_items.count(), item.elementCount());
                line.append(text);
                m_items.append(item);
                item.clear();
            }
            text.format(newItemFormat, m_items.count());
            line.append(text);
            item.add(pairs[i].m_type, pairs[i].m_text);
        } else if (pairs[i].m_type == SPET_COUNTRYCODE) {
            m_country = pairs[i].m_text;
        } else if (pairs[i].m_type == SPET_STATECODE) {
            m_state = pairs[i].m_text;
        } else {
            text.format(addElementFormat, item.elementCount(), m_items.count());
            line.append(text);
            item.add(pairs[i].m_type, pairs[i].m_text);
        }
        trace.info(lineFormat, line.c_str());
    }
    if (!item.isEmpty()) {
        trace.info(addLastItemFormat, m_items.count(), item.elementCount());
        m_items.append(item);
    }
}
