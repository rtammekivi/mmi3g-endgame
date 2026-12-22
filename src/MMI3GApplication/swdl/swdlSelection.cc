/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CASWDLString.h"
#include "libcImports.h"

struct CSwdlDeviceInfo;

struct CSwdlDeviceList {
    CSwdlDeviceInfo *at(int index) __asm__("FUN_08610208");
    int count() __asm__("FUN_0860eae8");
};

struct CSwdlDevice {
    int m_0[19];
    CSwdlDeviceList m_parts;
};

struct CSwdlVersionEntry;

struct CSwdlVersionTable {
    int count() __asm__("FUN_0860ead8");
    CSwdlVersionEntry *at(int index) __asm__("FUN_08610820");
};

struct CSwdlStringSet {
    void add(const CASWDLString &text) __asm__("FUN_08616010");
    void clear() __asm__("FUN_08622adc");
};

struct CSwdlDatabase {
    CSwdlVersionTable *versions() __asm__("FUN_08676c88");
};

CASWDLString partName(CSwdlDeviceInfo *part) __asm__("FUN_08609e88");
CASWDLString deviceName(const void *device) __asm__("FUN_08659c30");

struct CSwdlSelection {
    void addDevice(CSwdlStringSet *names, CSwdlDevice *device, CSwdlDeviceInfo *part) __asm__("FUN_086da2b4");
    void addDevices(CSwdlStringSet *names, CSwdlDevice *device) __asm__("FUN_086da338");
    void collect(CSwdlStringSet *names, int key, CSwdlStringSet *missing) __asm__("FUN_086da568");
    CASWDLString key(const CASWDLString &name, int kind, CSwdlDeviceInfo *part) __asm__("FUN_086d8af8");
    int isKnown(const CASWDLString &device, const CASWDLString &part) __asm__("FUN_086d92a8");
    int isMissing(const CASWDLString &part, const CASWDLString &device) { return isKnown(device, part) ^ 1; }
    int isCurrent(CSwdlVersionEntry *entry, int key, CASWDLString &text) __asm__("FUN_086d9ec8");
    int m_0[20];
    CSwdlDatabase *m_database;
};

void CSwdlSelection::addDevice(CSwdlStringSet *names, CSwdlDevice *device, CSwdlDeviceInfo *part)
{
    CASWDLString name = deviceName(device);
    names->add(key(name, 0, part));
    names->add(key(name, 1, part));
}

void CSwdlSelection::addDevices(CSwdlStringSet *names, CSwdlDevice *device)
{
    CSwdlDeviceList &parts = device->m_parts;
    for (short i = 0; i < parts.count(); i++) {
        if (isMissing(partName(parts.at(i)), deviceName(device)))
            addDevice(names, device, parts.at(i));
    }
}

void CSwdlSelection::collect(CSwdlStringSet *names, int key, CSwdlStringSet *missing)
{
    names->clear();
    CSwdlVersionTable *versions = m_database->versions();
    int count = versions->count();
    for (int i = 0; i < count; i++) {
        CSwdlVersionEntry *entry = versions->at(i);
        CASWDLString text;
        if (!isCurrent(entry, key, text)) {
            names->add(deviceName(entry));
            if (missing)
                missing->add(text);
        }
    }
}
