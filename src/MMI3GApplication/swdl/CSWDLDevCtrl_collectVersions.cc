/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN16CASWDLModuleInfoC1ERKS_=0x08626318 _ZN16CASWDLModuleInfoD1Ev=0x086df378 */
#include "CHBTrace.h"
#include "CSWDLDevCtrl.h"

extern const CHBTraceInfo tiCollectVersions __asm__("d_09ce3228");

extern const char sCSwdlDevCtrlCpp[] __asm__("s_095a8e20");
extern const char sColon[] __asm__("s_095a9cb8");
extern const char s0[] __asm__("s_095a9cbc");

void CSWDLDevCtrl::collectVersions(CHBString &name, int device, int &state, CSwdlStringList &modules,
                                   CSwdlIntList &current, CSwdlIntList &target)
{
    CHBTrace trace(&tiCollectVersions);
    if (modules.count() || target.count() || current.count())
        hbAssert(3137, sCSwdlDevCtrlCpp);
    name = deviceName(device);
    if ((device == 4 && dataContainer->isRadioDatabaseMissing())
        || (device == 6 && dataContainer->isSpeechDatabaseMissing())) {
        state = 1;
        return;
    }
    if ((device == 4 && !dataContainer->hasRadioDatabase()) || (device == 5 && !dataContainer->hasDvdDriver())
        || (device == 6 && !dataContainer->hasSpeechDatabase())) {
        state = 2;
        return;
    }
    CASWDLDeviceTable *devices = dataContainer->deviceTable();
    int i;
    for (i = 0; i < devices->count(); i++) {
        CASWDLDeviceEntry &entry = devices->at(i);
        if (entry.name() == CSwdlString(name)) {
            for (int j = 0; j < entry.moduleCount(); j++) {
                CASWDLModuleInfo info(entry.modules().at(j));
                modules.append(info.name().c_str());
                target.append(info.applicationVersion());
                current.append(info.bootloaderVersion());
            }
            break;
        }
    }
    if (i >= devices->count()) {
        state = 3;
    } else {
        CSwdlFileLineList &lines = dataContainer->versionLines();
        int k;
        for (k = 0; k < lines.count(); k++) {
            const CSwdlString &line = ((const CSwdlFileLineList &)lines)[k];
            if (line.startsWith(CSwdlString(sColon) + CSwdlString(name) + s0))
                break;
        }
        if (k < lines.count())
            state = 3;
        else
            state = 4;
    }
}
