/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memset=0x0804b7cc */
#include "CSopTask.h"

enum { VERSION_FIRST = 100, VERSION_FERRY = 101, VERSION_VEHICLE = 102 };

extern const char s_loadVersion[] __asm__("s_09917174");
extern const char s_badVersion[] __asm__("s_09917194");
extern const char s_loadVid[] __asm__("s_099171b4");
extern const char s_loadStart[] __asm__("s_099171d8");
extern const char s_loadOnRoad[] __asm__("s_09917200");
extern const char s_loadOffRoad[] __asm__("s_0991722c");
extern const char s_loadCarpark[] __asm__("s_09917258");
extern const char s_loadRestingArea[] __asm__("s_09917280");
extern const SKdvPoint noPoint __asm__("d_0943586c");

extern "C" void *memset(void *to, int value, unsigned size);

void CPosStream::readFlag(int *value)
{
    *value = readBit(1) != 0;
}

void CISPosKernel::init()
{
    m_roadState = 2;
    m_unknown8 = 0;
    m_waitTime = 1000;
    m_carparkMode = 0;
    m_restingArea = 0;
    m_unknown24 = 0;
    m_cycles = 0;
    m_metersOnRoad = 0;
    m_metersOffRoad = 0;
    m_lastVid = 0;
    memset(m_unknown44, 0, sizeof m_unknown44);
    memset(&m_start, 0, sizeof m_start);
    m_start = noPoint;
    m_distance = 0;
    m_quality = 75;
    m_ferryState = 0;
    m_unknown92 = 1;
    m_unknown96 = 0;
    m_isGpsReset = 0;
}

void CISPosKernel::save(CPosStream *stream)
{
    stream->writeInt(VERSION_VEHICLE);
    stream->writeId(m_lastVid);
    stream->writeInt(m_ferryState);
    stream->writeLong(sopTask()->m_sensors.vehicleId());
    stream->writePoint(&m_start);
    stream->writeLong(m_metersOnRoad);
    stream->writeLong(m_metersOffRoad);
    stream->writeFlag(m_carparkMode);
    stream->writeFlag(m_restingArea);
}

void CISPosKernel::load(CPosStream *stream)
{
    int version;
    int ferryState;
    int vehicleId;
    stream->readInt(&version);
    posTrace(&tracePosData, s_loadVersion, version);
    switch (version) {
    default:
        posTrace(&tracePosError, s_badVersion, version);
        return;
    case VERSION_VEHICLE:
        stream->readId(&m_lastVid);
        posTrace(&tracePosData, s_loadVid, m_lastVid);
    case VERSION_FERRY:
        stream->readInt(&ferryState);
        m_ferryState = ferryState;
    case VERSION_FIRST:
        stream->readLong(&vehicleId);
        stream->readPoint(&m_start);
        posTrace(&tracePosData, s_loadStart, m_start.m_x, m_start.m_y);
        stream->readLong(&m_metersOnRoad);
        posTrace(&tracePosData, s_loadOnRoad, m_metersOnRoad);
        stream->readLong(&m_metersOffRoad);
        posTrace(&tracePosData, s_loadOffRoad, m_metersOffRoad);
        stream->readFlag(&m_carparkMode);
        posTrace(&tracePosData, s_loadCarpark, m_carparkMode);
        stream->readFlag(&m_restingArea);
        posTrace(&tracePosData, s_loadRestingArea, m_restingArea);
    }
}
