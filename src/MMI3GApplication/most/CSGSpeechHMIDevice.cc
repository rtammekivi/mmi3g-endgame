/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN22CSGSpeechHMIDeviceStubC2Ev=0x089c917c _ZN22CSGSpeechHMIDeviceStubD2Ev=0x089c91b0 _ZN18CspeechhmiListenerC2Ev=0x089c8cdc _ZN16CspeechhmiReaderC2EPKc=0x09229260 _ZN16CspeechhmiReaderD2Ev=0x09229290 _ZTV18CSGSpeechHMIDevice=0x0971d7d8 _ZN18CSGSpeechHMIDeviceC1Ev=0x089c8cf4 _ZN18CSGSpeechHMIDeviceD1Ev=0x089c8e28 _ZN18CSGSpeechHMIDeviceD0Ev=0x089c8ec0 _ZThn20_N18CSGSpeechHMIDeviceD1Ev=0x089c8e1c _ZThn20_N18CSGSpeechHMIDeviceD0Ev=0x089c8eb4 _ZThn140_N18CSGSpeechHMIDeviceD1Ev=0x089c8e0c _ZThn140_N18CSGSpeechHMIDeviceD0Ev=0x089c8ea4 _ZN18CSGSpeechHMIDevice9connectedEP12Ctemicscpapi=0x089c8fc0 _ZThn136_N18CSGSpeechHMIDevice9connectedEP12Ctemicscpapi=0x089c8fb0 */
#include "CSGSpeechHMIDevice.h"

const char *speechHMIConnectionType() __asm__("FUN_0897a760");
unsigned speechHMIReaderPriority() __asm__("FUN_0897a774");
extern const char readerThread[] __asm__("s_0971d88c");
extern const char registerFailed[] __asm__("s_0971d8ac");
extern const char ready[] __asm__("s_0971d8ec");

CSGSpeechHMIDevice::CSGSpeechHMIDevice()
    : CspeechhmiReader(readerThread)
{
    CHBTrace trace(&speechHMIDeviceTrace);
    CSGSpeechHMIDeviceStub::updateState(0);
    setConnectionType(speechHMIConnectionType());
    setPriority(speechHMIReaderPriority());
    addListener(this);
    CSGSpeechHMIDeviceStub::updateState(1);
    init();
    if (start() != 1)
        trace.error(registerFailed);
}

CSGSpeechHMIDevice::~CSGSpeechHMIDevice()
{
    CHBTrace trace(&speechHMIDeviceTrace);
}

void CSGSpeechHMIDevice::connected(Ctemicscpapi *api)
{
    CHBTrace trace(&speechHMIDeviceTrace);
    trace.info(ready);
    updateState(2);
}
