/* cflags: -gcc=3.4 -Os -fcheck-new -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN6CAmpLCC1Ei=0x083700dc _ZN16CDeviceIdRequestC1Eijii=0x08063ac0 _ZN16CDeviceIdRequestD1Ev=0x08063ade */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAmpResolver __asm__("d_09cd9198");
extern const char msgAvailable[] __asm__("s_094971bc");
extern const char msgInstance[] __asm__("s_09497200");
extern const char msgInstantiate[] __asm__("s_09497230");

class CAmpLC {
public:
    CAmpLC(int instance);
    int instance() const __asm__("FUN_0836f54c");

private:
    int m_0[74];
};

struct SAmpNode {
    CAmpLC *m_amp;
    SAmpNode *m_next;
};

extern SAmpNode *ampList __asm__("d_09a33534");

struct SDeviceId {
    unsigned short m_0;
    unsigned short m_id;
};

class CDeviceIdList {
public:
    const SDeviceId &at(int index) const __asm__("FUN_08085cd4");
    int count() const { return m_count; }

private:
    int m_count;
};

class CDeviceIdRequest {
public:
    CDeviceIdRequest(int device, unsigned id, int flags, int mode);
    ~CDeviceIdRequest();
    int find(const CDeviceIdList &list) const __asm__("FUN_08065b9c");

private:
    int m_0[3];
};

class CAmpResolver {
public:
    static int resolveAmpInstID(unsigned functionBlock, const CDeviceIdList &devices) __asm__("FUN_0836da00");
};

int CAmpResolver::resolveAmpInstID(unsigned functionBlock, const CDeviceIdList &devices)
{
    CHBTrace trace(&traceAmpResolver);
    CDeviceIdRequest request(0x7fff, functionBlock << 8, 0, 1);
    for (int i = request.find(devices);
         i >= 0 && devices.count() > i && (devices.at(i).m_id >> 8) == functionBlock; i++) {
        int instance = (unsigned char)devices.at(i).m_id;
        trace.info(msgInstance, instance);
        SAmpNode *first = ampList;
        while (ampList) {
            if (instance == ampList->m_amp->instance()) {
                trace.info(msgAvailable, instance);
                break;
            }
            ampList = ampList->m_next;
        }
        if (!ampList) {
            trace.info(msgInstantiate, instance);
            SAmpNode *node = new SAmpNode();
            ampList = node;
            node->m_amp = new CAmpLC(instance);
            ampList->m_next = first;
        } else {
            ampList = first;
        }
    }
    return 255;
}
