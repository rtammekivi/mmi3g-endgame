/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavTripItemC1Ev=0x08e394b8 _ZN12CNavTripItemD1Ev=0x08e393e8 _ZN13CNavSignpostsC1Ei=0x08e34118 _ZN13CNavSignpostsD1Ev=0x08e34290 _ZN14CGSignPostInfoC1Ev=0x08340e70 _ZN14CGSignPostInfoD1Ev=0x08052a70 _ZN15CGSignpostEntryC1EiRK9CHBString=0x08340b54 _ZN16CNavTripItemDataC1ERKS_=0x08e3ef74 _ZN16CNavTripItemDataD1Ev=0x08e3ed6c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CNavSectionInfo.h"

extern const char s_convertSP[] __asm__("s_09847608");
extern const char s_sPType[] __asm__("s_09847618");
extern const char s_searchSPContainerInLd[] __asm__("s_09847634");
extern const char s_containerInLdDetectedSize[] __asm__("s_09847650");
extern const CHBTraceInfo traceBaseCGNavDevUtilConvertSignPost __asm__("d_09d0f770");

class CGSignpostEntry {
public:
    CGSignpostEntry(int type, const CHBString &text);
    ~CGSignpostEntry() {}

private:
    int m_type;
    CHBString m_text;
};

CGSignPostInfo &navSignpost(CGSignPostInfo &signpost, const CNavSignposts &source)
{
    CHBTrace trace(&traceBaseCGNavDevUtilConvertSignPost);
    if (trace.isEnabled(64))
        trace.debug(s_convertSP);
    signpost = CGSignPostInfo();
    for (int i = 0; i < source.count(); i++) {
        signpost.append(CGSignpostEntry(source.at(i).type(), source.at(i).text()));
        if (trace.isEnabled(64))
            trace.debug(s_sPType, i, source.at(i).m_type, source.at(i).m_text.c_str());
    }
    return signpost;
}

CGSignPostInfo &navSignpost(CGSignPostInfo &signpost, const CNavTripStart &source)
{
    CHBTrace trace(&traceBaseCGNavDevUtilConvertSignPost);
    CHBString text;
    signpost = CGSignPostInfo();
    CNavTripItem item;
    if (trace.isEnabled(64))
        trace.debug(s_searchSPContainerInLd);
    for (int i = 0; i < source.count(); i++) {
        item = source.at(i);
        if (item.format() == 21 && item.criterion() == 278) {
            CNavTripItemData data(item.data());
            if (trace.isEnabled(64))
                trace.debug(s_containerInLdDetectedSize, data.size());
            CNavSignposts signposts(16);
            signposts.load(data.data(2048));
            signpost = navSignpost(signpost, signposts);
        }
    }
    return signpost;
}
