/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CByteListC1Ev=0x08085636 _ZN9CByteListC1Ei=0x081b5dbc _ZN9CByteListD1Ev=0x0808588c _ZN11CFBlockListC1Ev=0x0806244c _ZN11CFBlockListD1Ev=0x080624a4 _ZN9CRegistryC1ERKS_=0x08063318 _ZN9CRegistryD1Ev=0x0806318c */
#include "CMOSTInfoPresCtrl.h"

extern const CHBTraceInfo traceRequestFBlockList __asm__("d_09d01ac0");
extern const char textRequestFBlockList[] __asm__("s_096a636c");
extern const char textRegistryNotValid[] __asm__("s_096a6384");
extern const char textNoServiceBroker[] __asm__("s_096a63b4");

void CMOSTInfoPresCtrl::requestFBlockList(const unsigned short &device)
{
    CHBTrace trace(&traceRequestFBlockList);
    int failed = 1;
    CFBlockList fblocks;
    trace.info(textRequestFBlockList, device);
    if (m_service) {
        int validity;
        CRegistry registry(m_service->getPublicRegistry(validity));
        if (validity == 2) {
            for (unsigned char i = 0; i < registry.size(); i++) {
                const SRegistryEntry &entry = registry.at(i);
                if ((entry.m_fblock >> 8) <= 0xef) {
                    unsigned short id = entry.m_deviceId;
                    if ((id == 0 && device == 0x100) || device == id) {
                        unsigned short fblock = entry.m_fblock;
                        fblocks.append(fblock);
                    }
                }
            }
            responseFBlockList(2, device, fblocks);
        } else {
            trace.error(textRegistryNotValid);
            responseFBlockList((int)failed, device, fblocks);
        }
    } else {
        trace.error(textNoServiceBroker);
        responseFBlockList((int)failed, device, fblocks);
    }
}
