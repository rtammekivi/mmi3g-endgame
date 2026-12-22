/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CNavContainerC1ERKS_=0x08e3ef74 _ZN13CNavContainerD1Ev=0x08e3ed6c */
#include "CNavRISegmentInfoList.h"
#include "CNavTrackpointList.h"

enum { POSITION_TYPE = 124, POSITION_KIND = 18, DETAILS_TYPE = 264, CONTAINER_KIND = 21 };

bool CNavTrackpoint::setDetails(int longitude, int latitude, const CNavLocationDescriptor &descriptor)
{
    bool ok = false;
    if (descriptor.type() == DETAILS_TYPE && descriptor.kind() == CONTAINER_KIND) {
        CNavContainer container(descriptor.container());
        CNavDataBuffer &buffer = container.buffer();
        buffer.rewind();
        unsigned char version = 0;
        unsigned short value = 0;
        buffer.readByte(&version);
        if (version == 0) {
            m_longitude = longitude;
            m_latitude = latitude;
            buffer.readShort(&m_flags);
            buffer.readInt(&m_timeHigh);
            buffer.readInt(&m_timeLow);
            buffer.readShort(&value);
            m_speed = value;
            buffer.readShort(&value);
            m_altitude = value;
            ok = true;
        }
    }
    return ok;
}

bool CNavTrackpoint::setLocation(const CNavLocationDescription &location)
{
    bool ok = true;
    int found = 0;
    clear();
    int count = location.count();
    if (count > 1) {
        for (int i = 0; i < count; i++) {
            if (location.at(i).type() == POSITION_TYPE) {
                if (location.at(i).kind() == POSITION_KIND) {
                    location.at(i).getPosition(m_longitude, m_latitude);
                    found++;
                }
            } else {
                const CNavLocationDescriptor &descriptor = location.at(i);
                if (setDetails(m_longitude, m_latitude, descriptor))
                    found++;
            }
        }
    }
    if (found != 2) {
        ok = false;
        clear();
    }
    return ok;
}

void CNavTrackpoint::getLocation(CNavLocationDescription &location) const
{
    int index = location.count();
    CNavLocationDescriptor &position = location[index];
    position.setPosition(POSITION_TYPE, POSITION_KIND, m_longitude, m_latitude);
    index++;
    location[index].clear();
    CNavContainer &container = location[index].container();
    CNavDataBuffer &buffer = container.resize(64);
    buffer.writeByte(0);
    buffer.writeShort(m_flags);
    buffer.writeInt(m_timeHigh);
    buffer.writeInt(m_timeLow);
    buffer.writeShort(m_speed);
    buffer.writeShort(m_altitude);
    location[index].setContainer(DETAILS_TYPE, container);
}
