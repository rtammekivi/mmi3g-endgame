/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN18CHBLogDevKindEntryC1ERKhRKP13CHBLogDevBase=0x0808da40 _ZN18CHBLogDevKindEntryD1Ev=0x0808da56 */
#include "CHBLogDevRegistry.h"

extern const char registryFile[] __asm__("s_093d7480");

int hbLowerBound(const CHBLogDevKindEntry &entry, const CHBLogDevKindMap &map, const CHBLogDevKindOrder &order)
{
    int low = 0;
    int count = map.count();
    while (count > 0) {
        int half = count / 2;
        int middle = low + half;
        bool less = order.compare(entry, map.at(middle)) < 0;
        if (less) {
            low = middle + 1;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
    return low;
}

CHBLogDevBase *CHBLogDevRegistry::find(unsigned char fblockId, void *context)
{
    CHBLogDevBase *found = 0;
    CHBLogDevKindEntry entry(fblockId, 0);
    int i = hbFindFirst(entry, m_kinds);
    if (i >= 0) {
        while (!found && m_kinds.count() > i && m_kinds.at(i).m_fblockId == fblockId) {
            if (m_kinds.at(i).m_device && context == (void *)m_kinds.at(i).m_device->m_68)
                found = m_kinds.at(i).m_device;
            i++;
        }
    }
    return found;
}

void CHBLogDevRegistry::add(unsigned char fblockId, CHBLogDevBase *device, void *context)
{
    if (!device) {
        hbAssertFailed(93, registryFile);
        return;
    }
    device->m_68 = (int)context;
    CHBLogDevKindEntry entry(fblockId, device);
    m_kinds.insert(entry);
}

CHBLogDevBase *CHBLogDevRegistry::find(unsigned short address) const
{
    CHBLogDevBase *device = 0;
    int i = m_addresses.find(address);
    if (i != -1)
        device = m_addresses.at(i).m_device;
    return device;
}
