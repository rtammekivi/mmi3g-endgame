/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CDABListItE6resizeEiRKt=0x0806b6c8 _ZN8CDABListItE6appendERKt=0x08064768 */

#include "CDABTunerPresCtrl.h"

enum {
    BACKGROUND_SCAN_ENTRY_SIZE = 3,
    MAX_BACKGROUND_SCAN_ENTRIES = 10
};

void CDABTunerPresCtrl::processStatusBackgroundScan()
{
    CSPHDABTunerEngineeringStub *stub = this;
    CDABList<unsigned short> &list = stub->getBackgroundScanList();
    const char *data = m_device->getBackgroundScanData().m_data.get().data();
    unsigned char count = m_device->getBackgroundScanData().m_count.get();
    unsigned available = m_device->getBackgroundScanData().m_data.get().size() / BACKGROUND_SCAN_ENTRY_SIZE;
    list.resize(0, 0);
    if (count > available)
        count = available;
    if (count > MAX_BACKGROUND_SCAN_ENTRIES)
        count = MAX_BACKGROUND_SCAN_ENTRIES;
    for (int i = 0, offset = 0; i < count; i++, offset += BACKGROUND_SCAN_ENTRY_SIZE) {
        unsigned short entry = data[offset] << 8;
        entry += (unsigned char)data[offset + 1];
        list.append(entry);
    }
    CSPHDABTunerEngineeringStub::notify(0xc0000019);
}
