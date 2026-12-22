/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN15CSwdlReadStreamC1Eii=086e4058 _ZN15CSwdlReadStreamD1Ev=086e40b8 _ZN17CSwdlStringVectorC1Eii=0860f394 _ZN17CSwdlStringVectorD1Ev=0860caa4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceDescription __asm__("d_09ce38d0");
extern const CHBTraceInfo traceGetBlock __asm__("d_09ce3978");
extern const CSwdlString mmiName __asm__("d_09ce4e1c");
extern const char sCommon[] __asm__("s_095b493c");
extern const char sExclusiveUpdate[] __asm__("s_095b4948");
extern const char sText[] __asm__("s_095b4958");
extern const char sText2[] __asm__("s_095b3bfc");
extern const char sCACtrlSoftwareDownloadCpp[] __asm__("s_095b3bd4");

int CACtrlSoftwareDownload::isDescriptionValid(const CSwdlByteVector &data, int count) const
{
    CHBTrace trace(&traceDescription);
    CSwdlReadStream stream(0, data.count());
    if (!stream.write(data))
        return 0;
    stream.rewind();
    CSwdlString name;
    unsigned char hardware;
    int version;
    for (int i = 0; i < count; i++) {
        if (!stream.read(255, name) || !stream.read(hardware) || !stream.read(version) || !stream.read(version))
            return 0;
    }
    if (stream.read(hardware))
        return 0;
    return 1;
}

CSwdlStringVector CACtrlSoftwareDownload::exclusiveUpdateDevices() const
{
    CSwdlStringVector devices(1, 1);
    CSwdlString names = m_container->metaInfo()->value(CSwdlString(sCommon), CSwdlString(sExclusiveUpdate));
    if (names.isEmpty())
        return devices;
    int start = 0;
    for (;;) {
        int end = names.find(CSwdlString(sText), start);
        if (end == -1)
            break;
        CSwdlString name = names.substr(start, end);
        name = name.trimmed();
        devices.append(name);
        start = end + 1;
    }
    CSwdlString name = names.substr(start);
    name = name.trimmed();
    devices.append(name);
    return devices;
}

int CACtrlSoftwareDownload::isBlockedByExclusiveUpdate(unsigned id) const
{
    if (id == 0xffff)
        return 0;
    CSwdlDevice *device = m_container->deviceTable().findByBusId(id, CSwdlString(sText2));
    if (!device)
        hbAssertFailed(5954, sCACtrlSoftwareDownloadCpp);
    CSwdlStringVector devices = exclusiveUpdateDevices();
    if ((device->name() == mmiName || devices.indexOf(device->name()) != -1) != 0) {
        return connectedDevices()->count() > 0;
    } else {
        if (connectedDevices()->count() == 1) {
            CSwdlDevice *connected = connectedDevices()->descriptionAt(0);
            if (!connected)
                hbAssertFailed(5969, sCACtrlSoftwareDownloadCpp);
            return connected->name() == mmiName || devices.indexOf(connected->name()) != -1;
        }
        return 0;
    }
}

