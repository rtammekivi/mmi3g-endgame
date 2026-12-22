/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN11CHBByteListC2Ev=0x08085636 _ZN17CBluetoothAddressC1Ev=0x089d605c _ZN17CBluetoothAddressC1ERKS_=0x089d6094 _ZN17CBluetoothAddressC1ERK12CMostPayload=0x089d6348 _ZN17CBluetoothAddressD1Ev=0x089d6044 _ZN21CBluetoothDeviceClassC1Ev=0x089d5f1c _ZN20CtemicMostDeviceInfoC2Ev=0x089ed5b0 _ZN20CtemicMostDeviceInfoC2EPK12CMostMessage=0x089ed68c _ZTV25CtemicbluetoothDeviceInfo=0x09722e64 _ZN25CtemicbluetoothDeviceInfoC1Ev=0x089d5c40 _ZN25CtemicbluetoothDeviceInfoC1EPK12CMostMessage=0x089d5bdc _Znwj=0x0807e738 _ZN12CMostPayloadC1Ei=0x0807dc60 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN17CHBMOSTDeviceStubC2Ev=0x08c55ea4 _ZN17CHBMOSTDeviceStubD2Ev=0x08c55ed0 _ZN16CSpeechSubSystemC2ERK20CMostSubSystemConfig=0x081cb43c _ZN16CSpeechSubSystemD2Ev=0x0854a6f4 _ZN25CSpeechSubSystemConfigPtrC1Ei=0x089de660 _ZN25CSpeechSubSystemConfigPtrD1Ev=0x089de46c _ZN22CSpeechSubSystemConfigC1EiPKci16CSpeechSourceMap=0x089de600 _ZN20CMostSubSystemConfigC2EiPKciRK16CSpeechSourceMap=0x081cbcec _ZN16CSpeechSourceMapC1Ev=0x081c419c _ZN16CSpeechSourceMapC1ERKS_=0x081c4e1c _ZN16CSpeechSourceMapD1Ev=0x081c412c _ZN13CSpeechSourceC1ERK9CHBStringiS2_iii=0x081c3bcc _ZN13CSpeechSourceD1Ev=0x081c3cc4 _ZTV14CGSpeechIOImpl=0x09724c9c _ZTV22CSpeechSubSystemConfig=0x09724fd8 _ZN14CGSpeechIOImplC1Ev=0x089de2f4 _ZN14CGSpeechIOImplD1Ev=0x089de264 _ZN14CGSpeechIOImplD0Ev=0x089de194 _ZdlPv=0x0807e414 */
#include "CGSpeechIOImpl.h"

unsigned speechSinkCount() __asm__("FUN_0897a5c0");
const char *speechSinkName(int sink) __asm__("FUN_0897a5d0");
extern const char configProxyName[] __asm__("s_09725004");

CSpeechSubSystemConfigPtr::CSpeechSubSystemConfigPtr(int id)
    : m_config(0)
{
    CHBString name;
    CSpeechSourceMap sources;
    for (unsigned char sink = 0; sink < speechSinkCount(); sink++) {
        name = speechSinkName((unsigned char)(sink + 1));
        sources.insert(sink + 1, CSpeechSource(name, 2, name, 0, 0, 0));
    }
    m_config = new CSpeechSubSystemConfig(id, configProxyName, 0, sources);
}

CSpeechSubSystemConfig::CSpeechSubSystemConfig(int id, const char *proxy, int flags, CSpeechSourceMap sources)
    : CMostSubSystemConfig(id, proxy, flags, CSpeechSourceMap(sources))
{
}
