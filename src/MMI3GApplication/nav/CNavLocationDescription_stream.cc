/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN22CNavLocationDescriptorC1Ev=0x08e394b8 _ZN22CNavLocationDescriptorD1Ev=0x08e393e8 _ZN7CHBListI22CNavLocationDescriptorEixEi=0x08e3ac14 _ZN7CHBListI22CNavLocationDescriptorE6appendERKS0_=0x08e3af24 */
#include "CNavRISegmentInfoList.h"

extern const CHBTraceInfo descriptionDumpTrace __asm__("d_09d110b0");
extern const char unknownCaller[] __asm__("s_09869c2c");
extern const char dumpText[] __asm__("s_09869c34");
extern const char dumpEntryText[] __asm__("s_09869c70");
extern const char writeCaller[] __asm__("s_09869c8c");
extern const char readCaller[] __asm__("s_09869cb4");

enum { DESCRIPTOR_MAXIMUM = 1024 };

void CNavLocationDescription::dump(int count, const char *caller) const
{
    CHBTrace trace(&descriptionDumpTrace);
    if (count < 0)
        count = m_count;
    if (!caller)
        caller = unknownCaller;
    trace.info(dumpText, caller, count);
    if (count >= 0) {
        for (int i = 0; i < count; i++) {
            trace.info(dumpEntryText, i);
            at(i).dump();
        }
    }
}

bool CNavLocationDescription::write(CNavDataBuffer &buffer) const
{
    bool isWritten = true;
    int count = m_descriptors.m_count;
    buffer.writeCount(count);
    for (int i = 0; i < count && isWritten; i++)
        isWritten = at(i).write(buffer);
    dump(count, writeCaller);
    return isWritten;
}

bool CNavLocationDescription::append(const CNavLocationDescriptor &descriptor)
{
    if (m_descriptors.count() > m_count) {
        m_descriptors[m_count] = descriptor;
        m_count++;
    } else {
        m_descriptors.append(descriptor);
        m_count = m_descriptors.count();
    }
    return true;
}

CNavLocationDescriptor &CNavLocationDescription::operator[](int index)
{
    if (index < 0)
        index = m_descriptors.count() - 1;
    if (m_descriptors.count() <= index && index == m_descriptors.count() && index == m_count) {
        CNavLocationDescriptor descriptor;
        if (append(descriptor)) {
            m_count = index + 1;
            return m_descriptors[index];
        }
    }
    return m_descriptors[index];
}

bool CNavLocationDescription::readFromStream(const CMostPayload &payload)
{
    bool isRead = true;
    clear();
    int count = 0;
    CHBByteReader reader(payload);
    reader.readCount(count);
    if (count >= 0) {
        if (count > DESCRIPTOR_MAXIMUM)
            count = DESCRIPTOR_MAXIMUM;
        int i;
        for (i = 0; i < count && isRead; i++)
            isRead = (*this)[i].read(payload);
        m_count = i;
        dump(count, readCaller);
    } else
        isRead = false;
    return isRead;
}
