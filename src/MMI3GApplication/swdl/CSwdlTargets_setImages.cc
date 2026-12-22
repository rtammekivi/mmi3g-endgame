/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN14CSwdlDeviceJobC1EP12CSwdlTargetsPi=0x086dbc90 */
#include "CASWDLString.h"
#include "CHBTrace.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size);

extern const CHBTraceInfo s_descriptionTrace __asm__("d_09ce55ec");
extern const char s_gotDescription[] __asm__("s_095ca8d0");
extern const char s_addingImage[] __asm__("s_095ca8ec");

struct CSwdlImage {
    CASWDLString name() const __asm__("FUN_08609e88");
    int m_0[6];
    int m_isSelected;
};

struct CSwdlImages {
    CSwdlImage &at(int index) const __asm__("FUN_08644dcc");
    CSwdlImages &operator=(const CSwdlImages &images) __asm__("FUN_08648508");
    int m_count;
    int m_4[3];
};

struct CSwdlTargets;

class CSwdlDeviceJob {
public:
    CSwdlDeviceJob(CSwdlTargets *targets, int *state);
    int prepare() __asm__("FUN_086dadb0");
    void add(const CASWDLString &name) __asm__("FUN_086dd7fc");
    int start() __asm__("FUN_086dcfdc");
    int m_0[35];
};

struct CSwdlTargets {
    void setImages(const CSwdlImages &images) __asm__("FUN_086d4a74");
    int m_0[79];
    int m_13c[10];
    CSwdlDeviceJob *m_job;
    int m_state;
    CSwdlImages m_images;
};

void CSwdlTargets::setImages(const CSwdlImages &images)
{
    CHBTrace trace(&s_descriptionTrace);
    if (trace.isEnabled(64))
        trace.debug(s_gotDescription);
    m_images = images;
    if (!m_job)
        m_job = new CSwdlDeviceJob(this, &m_state);
    if (m_job->prepare()) {
        for (unsigned char i = 0; i < images.m_count; i++) {
            if (images.at(i).m_isSelected) {
                if (trace.isEnabled(64))
                    trace.debug(s_addingImage, images.at(i).name().c_str());
                CASWDLString name = images.at(i).name();
                m_job->add(name);
            }
        }
    }
    m_job->start();
}
