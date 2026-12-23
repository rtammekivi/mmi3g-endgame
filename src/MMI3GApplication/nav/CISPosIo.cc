/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 labs=0x08049574 __fpscr_values=0x09a61230 */
#include "CISPosIo.h"

extern "C" void *memset(void *target, int value, unsigned size);
extern "C" long labs(long value);

extern const char s_unknownState[] __asm__("s_0991755c");
extern const char s_save[] __asm__("s_099175a8");
extern const char s_load[] __asm__("s_099175b4");
extern const char s_loadVersion[] __asm__("s_099175c0");
extern const char s_badVersion[] __asm__("s_099175e4");

int isNoPosition(const CISPosGeo *position) __asm__("FUN_0827c2f0");
void traceData(SPosTrace *trace, const char *name, const void *data, int size) __asm__("FUN_08e82e0c");
void resetStartState() __asm__("FUN_0829a430");

int CISPosMainObj::isClosed(IPath *path)
{
    int isLeft = m_car.isDrivingLeft() ^ 1;
    return path->getAttributes()->isClosed(isLeft);
}

void CISPosIo::writeSatellites(SPosSatelliteMessage *message)
{
    if (!message)
        return;
    memset(message, 0, sizeof(*message));
    const SPosSatellites *satellites = getPosition()->m_car.getSatellites();
    if (getPosition()->m_car.getSatelliteState() <= 0)
        return;
    message->m_isValid = 1;
    switch (satellites->m_fix) {
    default:
        message->m_fix = 0;
        break;
    case 1:
        message->m_fix = 1;
        break;
    case 2:
        message->m_fix = 2;
        break;
    case 3:
        message->m_fix = 3;
        break;
    }
    if (message->m_fix == 3)
        message->m_dilution = satellites->m_dilution / 10;
    message->m_time[0] = satellites->m_time[0];
    message->m_time[1] = satellites->m_time[1];
    message->m_time[2] = satellites->m_time[2];
    message->m_time[3] = satellites->m_time[3];
    message->m_time[4] = satellites->m_time[4];
    message->m_time[5] = satellites->m_time[5];
    if (satellites->m_fix == 0)
        return;
    if (satellites->m_longitude >= 0)
        message->m_isEast = 1;
    else
        message->m_isEast = 0;
    if (satellites->m_latitude >= 0)
        message->m_isNorth = 1;
    else
        message->m_isNorth = 0;
    int longitude = labs(satellites->m_longitude) / 10;
    int latitude = labs(satellites->m_latitude) / 10;
    message->m_longitudeDegrees = longitude / 100000;
    message->m_longitudeMinutes = longitude * 6 / 10000 % 60;
    message->m_longitudeSeconds = longitude * 18 / 500 % 60;
    message->m_latitudeDegrees = latitude / 100000;
    message->m_latitudeMinutes = latitude * 6 / 10000 % 60;
    message->m_latitudeSeconds = latitude * 18 / 500 % 60;
}

void CISPosIo::writeSummary()
{
    memset(&m_summary, 0, sizeof(m_summary));
    switch (m_result.m_state) {
    case 0:
        m_summary.m_state = SPosSummary::State_None;
        getPosition()->m_basket.write(&m_summary);
        return;
    case 18:
        m_summary.m_state = SPosSummary::State_Search;
        break;
    case 1:
        if (getPosition()->getFixState() <= 1)
            m_summary.m_state = SPosSummary::State_Search;
        else
            m_summary.m_state = SPosSummary::State_Fix;
        break;
    case 4:
        if (getPosition()->getFixState() <= 1) {
            m_summary.m_state = SPosSummary::State_Search;
        } else {
            m_summary.m_position = m_result.m_position;
            if (m_result.m_amount > 0) {
                m_summary.m_state = SPosSummary::State_OnRoad;
                m_summary.m_link = m_result.getLink();
                m_summary.m_offset = m_result.m_candidates[0].m_offset;
                m_summary.m_match = m_result.m_candidates[0].m_match;
            } else {
                m_summary.m_state = SPosSummary::State_OffRoad;
            }
        }
        break;
    default:
        navTrace(&posStateTrace, s_unknownState);
        m_summary.m_state = SPosSummary::State_Fix;
        break;
    }
    m_summary.m_heading = getVehicle()->m_direction;
    m_summary.m_time = m_result.m_time;
    m_summary.m_speed = static_cast<short>(getVehicle()->m_carSpeed);
    writeSatellites(&m_summary.m_satellites);
    m_summary.m_86 = 0;
    m_summary.m_fixState = getPosition()->getFixState();
    m_summary.m_version = 5;
    getPosition()->m_basket.write(&m_summary);
}

void CISPosIo::write()
{
    m_result.m_80 = 0;
    if (isNoPosition(&m_result.m_position))
        m_result.m_position = *getLastPosition();
    getPosition()->m_basket.write(&m_result);
    writeSummary();
}

void CISPosIo::save()
{
    char *data;
    UInt32 size;
    CISPosWriter stream;
    getPosition()->getStorage(&data, &size);
    if (!data)
        return;
    stream.open(data, size);
    stream.write(101);
    getPosition()->m_kernel.save(stream);
    getPosition()->m_falts.save(stream);
    if (stream.isWritten()) {
        const char *start = data;
        traceData(&posStartTrace, s_save, start, stream.length());
    }
}

void CISPosIo::load()
{
    char *data;
    UInt32 size;
    CISPosReader stream;
    getPosition()->getStorage(&data, &size);
    if (!data)
        return;
    stream.open(data, size);
    if (stream.isValid()) {
        const char *start = data;
        traceData(&posStartTrace, s_load, start, stream.size());
        getPosition()->m_isOldStorage = 0;
        int version;
        stream.read(version);
        navTrace(&posInfoTrace, s_loadVersion, version);
        switch (version) {
        default:
            navTrace(&posErrorTrace, s_badVersion, version);
            break;
        case 100:
            getPosition()->m_isOldStorage = 1;
        case 101:
            getPosition()->m_kernel.load(stream);
            getPosition()->m_falts.load(stream);
            break;
        }
    }
    if (!stream.isValid())
        clear();
}

void CISPosIo::start()
{
    if (getPosition()->m_basket.hasStart()) {
        if (getPosition()->m_basket.readStart(&m_start) == 1) {
            resetStartState();
            getPosition()->m_car.setPosition(m_start.m_position, m_start.m_direction);
            traceStart();
            return;
        }
        getPosition()->m_basket.clearStart();
    }
    load();
}
