/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CNavContainerC1Ev=0x08e3ecec _ZN13CNavContainerD1Ev=0x08e3ed6c _ZN7CHBListIP17CNavRISegmentInfoE6appendERKS1_=0x0805f580 _ZN7CHBListIP17CNavRISegmentInfoE6resizeEiRKS1_=0x080774b0 */
#include "CNavRISegmentInfoList.h"

extern template struct CHBList<CNavRISegmentInfo *>;

extern const CHBTraceInfo writeTrace __asm__("d_09d10fe8");
extern const CHBTraceInfo readTrace __asm__("d_09d10ff4");
extern const CHBTraceInfo storeTrace __asm__("d_09d11000");
extern const CHBTraceInfo removeAllTrace __asm__("d_09d11018");
extern const char unknownInfoText[] __asm__("s_098690a8");
extern const char writeFailedText[] __asm__("s_09869114");
extern const char removeAllText[] __asm__("s_09869194");
extern const char noText[] __asm__("s_098691b8");
extern const char countErrorText[] __asm__("s_0986926c");
extern const char readFailedText[] __asm__("s_098692b0");

bool hasReadError(const CNavDataBuffer &buffer) __asm__("FUN_08df0450");

bool CNavRISegmentInfoList::isListInfo(int type) const
{
    bool isList = true;
    switch (type) {
    case 1:
    case 2:
    case 3:
    case 9:
    case 10:
    case 12:
        isList = false;
        break;
    default:
        isList = true;
    }
    return isList;
}

int CNavRISegmentInfoList::count() const
{
    int count = 0;
    if (m_flags) {
        if (isSet(1))
            count = 1;
        count += isSet(2);
        count += isSet(3);
        count += isSet(9);
        count += isSet(10);
        count += isSet(12);
    }
    return m_infos.count() + count;
}

int CNavRISegmentInfoList::storeStandardInfoId(const CNavRISegmentInfo &info)
{
    int ok = 1;
    CHBTrace trace(&storeTrace);
    int type = info.type();
    if (type == 1) {
        info.getValue(m_first);
    } else if (type == 2) {
        info.getValue(m_second);
    } else if (type == 3) {
        ok = info.getText(m_text);
    } else if (type == 9) {
        ok = info.getValue(m_speedLimit);
    } else if (type == 10) {
        m_isUrban = 1;
    } else if (type == 12) {
        info.getValue(m_roadClass);
    } else {
        trace.info(unknownInfoText);
        ok = 0;
    }
    if (ok)
        m_flags |= 1 << type;
    return ok;
}

int CNavRISegmentInfoList::write2Stream(CNavDataBuffer &buffer) const
{
    int ok = 1;
    CHBTrace trace(&writeTrace);
    buffer.writeCount(count());
    if (isSet(1)) {
        buffer.writeByte(1);
        buffer.writeCount(m_first);
    }
    if (isSet(2)) {
        buffer.writeByte(2);
        buffer.writeCount(m_second);
    }
    if (isSet(3)) {
        buffer.writeByte(3);
        buffer.writeText(m_text);
    }
    if (isSet(9)) {
        buffer.writeByte(9);
        buffer.writeShort(m_speedLimit);
    }
    if (isSet(10))
        buffer.writeByte(10);
    if (isSet(12)) {
        buffer.writeByte(12);
        buffer.writeByte(m_roadClass);
    }
    int size = m_infos.count();
    CNavRISegmentInfo *info = 0;
    for (int i = 0; i < size; i++) {
        info = infoAt(i);
        if (info)
            ok = info->write2Stream(buffer);
    }
    if (!ok)
        trace.info(writeFailedText);
    return ok;
}

void CNavRISegmentInfoList::removeAll()
{
    CHBTrace trace(&removeAllTrace);
    trace.info(removeAllText);
    CHBString empty(noText);
    m_text = empty;
    m_first = -1;
    m_second = -1;
    m_speedLimit = 0;
    m_isUrban = 0;
    m_roadClass = -1;
    m_hasExtended = 0;
    m_flags = 0;
    int size = m_infos.count();
    for (int i = 0; i < size; i++) {
        CNavRISegmentInfo *info = infoAt(i);
        delete info;
    }
    m_infos.resize(0, 0);
}

int CNavRISegmentInfoList::count(int type) const
{
    int count = 0;
    int size = m_infos.count();
    for (int i = 0; i < size; i++) {
        CNavRISegmentInfo *info = infoAt(i);
        if (info && type == info->type())
            count++;
    }
    return count;
}

static inline int isValidIndex(int index, int size)
{
    return (index >= 0) & (index < size);
}

const CNavRISegmentInfo *CNavRISegmentInfoList::find(int type, int index) const
{
    const CNavRISegmentInfo *result = 0;
    int size = m_infos.count();
    if (isValidIndex(index, size)) {
        int found = 0;
        bool isFound = false;
        for (int i = 0; i < size && !isFound; i++) {
            const CNavRISegmentInfo *info = infoAt(i);
            if (info && type == info->type()) {
                if (found == index) {
                    isFound = true;
                    result = info;
                } else {
                    found++;
                }
            }
        }
    }
    return result;
}

bool CNavRISegmentInfoList::getContainer(int type, CNavContainer &container) const
{
    bool ok = false;
    container.clear();
    const CNavRISegmentInfo *info = find(type, 0);
    if (info)
        ok = info->getContainer(container);
    return ok;
}

bool CNavRISegmentInfoList::getPosition(int type, int &longitude, int &latitude) const
{
    bool ok = false;
    longitude = 0;
    latitude = 0;
    const CNavRISegmentInfo *info = find(type, 0);
    if (info)
        ok = info->getPosition(longitude, latitude);
    return ok;
}

bool CNavRISegmentInfoList::getSecondValue(int type, int &value) const
{
    bool ok = false;
    value = 0;
    const CNavRISegmentInfo *info = find(type, 0);
    if (info)
        ok = info->getSecondValue(value);
    if (!ok && type == 9 && isSet(9)) {
        ok = true;
        value = m_speedLimit;
    }
    return ok;
}

bool CNavRISegmentInfoList::getValue(int type, int &value) const
{
    bool ok = false;
    value = 0;
    const CNavRISegmentInfo *info = find(type, 0);
    if (info)
        ok = info->getValue(value);
    if (!ok && isSet(type)) {
        ok = true;
        switch (type) {
        case 1:
            value = m_first;
            break;
        case 2:
            value = m_second;
            break;
        case 9:
            value = m_speedLimit;
            break;
        case 10:
            value = m_isUrban;
            break;
        case 12:
            value = m_roadClass;
            break;
        default:
            ok = false;
            break;
        }
    }
    return ok;
}

bool CNavRISegmentInfoList::getText(int type, CHBString &text) const
{
    bool ok = false;
    CHBString empty(noText);
    text = empty;
    const CNavRISegmentInfo *info = find(type, 0);
    if (info)
        ok = info->getText(text);
    if (!ok && type == 3 && isSet(3)) {
        ok = true;
        text = m_text;
    }
    return ok;
}

bool CNavRISegmentInfoList::readManeuverPosition(const CNavRISegmentInfo *info, int &longitude, int &latitude, int &first, int &second) const
{
    bool ok = false;
    longitude = 0;
    latitude = 0;
    first = 0;
    second = 0;
    if (info && (info->type() == 22 || info->type() == 42)) {
        CNavContainer container;
        ok = info->getContainer(container);
        if (ok) {
            CNavDataBuffer &buffer = container.buffer();
            ok = info->getPosition(longitude, latitude);
            buffer.readCount(&first);
            buffer.readCount(&second);
            if (hasReadError(buffer))
                ok = false;
        }
    }
    return ok;
}

bool CNavRISegmentInfoList::getManeuverPosition(int type, int &longitude, int &latitude, int &first, int &second) const
{
    bool ok = false;
    longitude = 0;
    latitude = 0;
    first = 0;
    second = 0;
    const CNavRISegmentInfo *info = find(type, 0);
    if (info)
        ok = readManeuverPosition(info, longitude, latitude, first, second);
    return ok;
}

bool CNavRISegmentInfoList::getLevels(int &first, int &second) const
{
    bool ok = false;
    first = -1;
    second = -1;
    const CNavRISegmentInfo *info = find(15, 0);
    if (info)
        ok = info->getValue(first);
    info = find(16, 0);
    if (info && info->getValue(second))
        ok = true;
    return ok;
}

bool CNavRISegmentInfoList::getInfo14(int &value) const
{
    bool ok = false;
    value = 0;
    const CNavRISegmentInfo *info = find(14, 0);
    if (info)
        ok = info->getInfo14(value);
    return ok;
}

bool CNavRISegmentInfoList::getInfo13(int &value) const
{
    bool ok = false;
    value = 0;
    const CNavRISegmentInfo *info = find(13, 0);
    if (info)
        ok = info->getInfo13(value);
    return ok;
}

bool CNavRISegmentInfoList::getLocation(CNavLocationDescription &location) const
{
    bool ok = false;
    location.clear();
    const CNavRISegmentInfo *info = find(6, 0);
    if (info)
        ok = info->getLocation(location);
    return ok;
}

bool CNavRISegmentInfoList::getName(CHBString &name, int index) const
{
    bool ok = false;
    const CNavRISegmentInfo *info = find(11, index);
    if (info)
        ok = info->getText(name);
    return ok;
}

void CNavRISegmentInfoList::copy(const CNavRISegmentInfoList &other)
{
    removeAll();
    m_text = other.m_text;
    m_first = other.m_first;
    m_second = other.m_second;
    m_speedLimit = other.m_speedLimit;
    m_isUrban = other.m_isUrban;
    m_roadClass = other.m_roadClass;
    m_hasExtended = other.m_hasExtended;
    m_flags = other.m_flags;
    m_default = other.m_default;
    int size = other.m_infos.count();
    CNavRISegmentInfo *info = 0;
    for (int i = 0; i < size; i++) {
        info = other.infoAt(i);
        m_infos.append(copyInfo(info));
    }
}

int CNavRISegmentInfoList::readFromStream(const CMostPayload &payload)
{
    CHBTrace trace(&readTrace);
    int ok = 1;
    CHBByteReader reader(payload);
    removeAll();
    int size = 0;
    reader.readCount(size);
    if (static_cast<unsigned>(size) > MAXIMUM) {
        size = 0;
        ok = 0;
    }
    CNavRISegmentInfo *info = 0;
    for (int i = 0; i < size && succeeded(ok); i++) {
        if (!info)
            info = CNavRISegmentInfo::create();
        else
            info->clear();
        ok = 0;
        if (info) {
            ok = info->readFromStream(payload);
            if (ok) {
                int infoType = info->type();
                int type = info->type();
                if (isListInfo(infoType)) {
                    if (type < 32)
                        m_flags |= 1 << type;
                    else
                        m_hasExtended = 1;
                    CNavRISegmentInfo *added = info;
                    m_infos.append(added);
                    info = 0;
                } else {
                    ok = storeStandardInfoId(*info);
                }
            }
        }
    }
    if (info)
        CNavRISegmentInfo::destroy(info);
    if (size != count()) {
        trace.info(countErrorText);
        ok = 0;
    }
    if (!ok)
        trace.info(readFailedText);
    return ok;
}
