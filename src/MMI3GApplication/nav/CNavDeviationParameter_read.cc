/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CNavDataBuffer.h"

int hasReadError(const CNavDataBuffer &buffer) __asm__("FUN_08df0450");

class CNavTrailId {
public:
    int clear(int isKept) __asm__("FUN_081b03e4");
    bool read(CNavDataBuffer &buffer) __asm__("FUN_081b0544");
};

class CNavDeviationPlace {
public:
    virtual ~CNavDeviationPlace();
    virtual bool read(CNavDataBuffer &buffer);
    void clear() __asm__("FUN_08e3db70");
};

class CNavDeviationParameter {
public:
    enum { POSITION = 0, DISTANCE = 1, PLACE = 2, SEGMENT = 3, SECTION = 4, TRAIL = 5 };

    bool readKind(int *kind) __asm__("FUN_08e3e50c");
    bool readDistance(int *distance) __asm__("FUN_08e3e56c");
    bool readPlace(CNavDeviationPlace *place) __asm__("FUN_08e3e610");
    bool readSegment(int *isForward, int *length, CNavTrailId *first) __asm__("FUN_08e3e678");
    bool readSection(int *isForward, int *length, CNavTrailId *first, CNavTrailId *last) __asm__("FUN_08e3e71c");
    bool readTrail(int *length, CNavTrailId *trail, int first, int last) __asm__("FUN_08e3e7d8");

private:
    CNavDataBuffer &buffer(int capacity = 2048) const __asm__("FUN_08e3ee64");
};

bool CNavDeviationParameter::readKind(int *kind)
{
    bool isRead = false;
    *kind = 0;
    CNavDataBuffer &data = buffer();
    data.rewind();
    unsigned short value;
    data.readShort(&value);
    if (!hasReadError(data)) {
        *kind = value;
        isRead = true;
    }
    return isRead;
}

bool CNavDeviationParameter::readDistance(int *distance)
{
    bool isRead = false;
    *distance = 0;
    CNavDataBuffer &data = buffer();
    int kind;
    if (readKind(&kind)) {
        if (kind == DISTANCE) {
            isRead = true;
            unsigned size = data.size();
            if (size > 5)
                data.readCount(distance);
            else if (size == 4) {
                unsigned short value = 0;
                data.readShort(&value);
                *distance = value;
            } else
                isRead = false;
        } else if (kind == POSITION)
            isRead = true;
    }
    if (hasReadError(data)) {
        isRead = false;
        *distance = 0;
    }
    return isRead;
}

bool CNavDeviationParameter::readPlace(CNavDeviationPlace *place)
{
    bool isRead = false;
    CNavDataBuffer &data = buffer();
    int kind;
    if (readKind(&kind) && kind == PLACE)
        isRead = place->read(data);
    if (!isRead)
        place->clear();
    return isRead;
}

bool CNavDeviationParameter::readSegment(int *isForward, int *length, CNavTrailId *first)
{
    bool isRead = false;
    CNavDataBuffer &data = buffer();
    int kind;
    if (readKind(&kind)) {
        unsigned char value;
        data.readByte(&value);
        *isForward = 0;
        if (value)
            *isForward = 1;
        data.readInt(length);
        if (kind == SEGMENT)
            isRead = first->read(data);
    }
    if (!isRead) {
        *isForward = 0;
        *length = 0;
        first->clear(0);
    }
    return isRead;
}

bool CNavDeviationParameter::readSection(int *isForward, int *length, CNavTrailId *first, CNavTrailId *const last)
{
    bool isRead = false;
    CNavDataBuffer &data = buffer();
    int kind;
    if (readKind(&kind)) {
        unsigned char value;
        data.readByte(&value);
        *isForward = 0;
        if (value)
            *isForward = 1;
        data.readInt(length);
        if (kind == SECTION) {
            isRead = first->read(data);
            if (isRead)
                isRead = last->read(data);
        }
    }
    if (!isRead) {
        *isForward = 0;
        *length = 0;
        first->clear(0);
        last->clear(0);
    }
    return isRead;
}

bool CNavDeviationParameter::readTrail(int *length, CNavTrailId *trail, int first, int last)
{
    bool isRead = false;
    CNavDataBuffer &data = buffer();
    int kind;
    if (readKind(&kind) && kind == TRAIL) {
        data.readInt(length);
        isRead = trail->read(data);
        if (isRead) {
            data.readCount(&first);
            data.readCount(&last);
        }
    }
    if (!isRead) {
        *length = 0;
        trail->clear(0);
        first = 0;
        last = 0;
    }
    return isRead;
}
