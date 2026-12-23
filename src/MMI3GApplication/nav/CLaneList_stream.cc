/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN10CLaneEntryC1Ev=0x08e3c57c _ZN10CLaneEntryD1Ev=0x08e3c5b8 _ZN7CHBListI10CLaneEntryED1Ev=0x08e3c7d0 _ZNK7CHBListI10CLaneEntryEixEi=0x08d76488 _ZN7CHBListI10CLaneEntryE6appendERKS0_=0x081ef9fc _ZN7CHBListIhE6resizeEiRKh=0x08066840 _ZN7CHBListIhE6appendERKh=0x08066ae0 _ZdaPv=0x0807e79c */
#include "CHBList.h"
#include "navStreamObject.h"

extern template struct CHBList<unsigned char>;

enum { LANE_MAXIMUM = 64 };

class CLaneDirections {
public:
    virtual ~CLaneDirections();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const;
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3da00");

private:
    CHBList<unsigned char> m_directions;
};

class CLaneEntry {
public:
    CLaneEntry();
    virtual ~CLaneEntry();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const;
    CLaneEntry &operator=(const CLaneEntry &other) __asm__("FUN_081d05d0");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3c620");
    bool writeLane(CNavDataBuffer &buffer) const __asm__("FUN_08e3c6ac");

private:
    int m_type;
    CLaneDirections m_directions;
    int m_marking;
};

void clearLanes(CHBList<CLaneEntry> *lanes) __asm__("FUN_08e2b830");

class CLaneList {
public:
    virtual ~CLaneList();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3c9c4");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3c8c4");

private:
    CHBList<CLaneEntry> m_lanes;
};

template CHBList<CLaneEntry>::~CHBList();
extern template struct CHBList<CLaneEntry>;

bool CLaneEntry::readFromStream(const CMostPayload &payload)
{
    unsigned char value;
    CHBByteReader reader(payload);
    reader.read(value);
    m_type = value;
    bool isRead = m_directions.readFromStream(payload);
    reader.read(value);
    m_marking = value;
    if (reader.isReadErr())
        isRead = false;
    return isRead;
}

bool CLaneList::readFromStream(const CMostPayload &payload)
{
    bool isRead = true;
    clearLanes(&m_lanes);
    int count = 0;
    CHBByteReader reader(payload);
    reader.readCount(count);
    if (count > LANE_MAXIMUM) {
        count = 0;
        isRead = false;
    }
    CLaneEntry lane;
    for (int i = 0; i < count && isRead; i++) {
        isRead = lane.readFromStream(payload);
        m_lanes.append(lane);
    }
    if (reader.isReadErr())
        isRead = false;
    return isRead;
}

bool CLaneList::write(CNavDataBuffer &buffer) const
{
    bool isWritten = true;
    int count = m_lanes.count();
    if (count > LANE_MAXIMUM) {
        isWritten = false;
        count = LANE_MAXIMUM;
    }
    buffer.writeCount(count);
    CLaneEntry lane;
    for (int i = 0; i < count && isWritten; i++) {
        lane = m_lanes[i];
        isWritten = lane.writeLane(buffer);
    }
    return isWritten;
}

bool CLaneDirections::readFromStream(const CMostPayload &payload)
{
    bool isRead = true;
    m_directions.resize(0, 0);
    int count = 0;
    CHBByteReader reader(payload);
    reader.readCount(count);
    if (count > LANE_MAXIMUM) {
        count = 0;
        isRead = false;
    }
    for (int i = 0; i < count; i++) {
        unsigned char direction;
        reader.read(direction);
        m_directions.append(direction);
    }
    if (reader.isReadErr())
        isRead = false;
    return isRead;
}
