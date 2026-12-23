/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CFeatureRefC1EP12CFeatureNode=0x08e5ac24 _ZN11CFeatureRefC1ERKS_=0x08e5e69c _ZN11CFeatureRefD1Ev=0x08e5a73c _ZN7CSetRefC1EP9CCsetType=0x08e6ab78 _ZN7CSetRefD1Ev=0x08e6ab98 _ZN9CCsetTypeC1ERK7CSetRefS2_=0x08e6b4d8 _ZN9CCsetTypeC1ERK7CSetRefRK8CPathRef=0x08e6b6fc */
#include "CUnifiableTypes.h"

class CHBTraceInfo;
extern const CHBTraceInfo setUnificationTrace __asm__("d_09d114fc");
extern const CHBTraceInfo pathUnificationTrace __asm__("d_09d11508");
extern const char textUnifyingSets[] __asm__("s_0986e268");
extern int isSetEmpty __asm__("d_09d11514");

class CHBTrace {
public:
    CHBTrace(const CHBTraceInfo *info);
    ~CHBTrace();
    void print(const char *format, ...) __asm__("FUN_08079ddc");

private:
    int m_0;
};

CCsetType *getCsetType(CFeatureNode *type) __asm__("FUN_08e5eec8");

CFeatureRef CCsetType::unifyType(const CFeatureRef &other)
{
    CHBTrace trace(&setUnificationTrace);
    if (other->slot11())
        return CFeatureRef((CFeatureNode *)(CFufNode *)this);
    CCsetType *set = getCsetType(other.m_node);
    if (!set)
        return CFeatureRef(0);
    trace.print(textUnifyingSets, getKind().text(), describeSet().text(), other->describe().text());
    CFeatureRef type((CFeatureNode *)(CFufNode *)new CCsetType(CSetRef(this), CSetRef(set)));
    if (isSetEmpty)
        return CFeatureRef(0);
    return type;
}

CFeatureRef CCsetType::unifySpec(const CPathRef &spec)
{
    CHBTrace trace(&pathUnificationTrace);
    CFeatureRef type((CFeatureNode *)(CFufNode *)new CCsetType(CSetRef(this), spec));
    if (isSetEmpty)
        return CFeatureRef(0);
    return type;
}
