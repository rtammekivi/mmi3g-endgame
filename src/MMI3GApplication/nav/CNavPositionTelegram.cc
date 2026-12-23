/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-gcse -fno-cse-follow-jumps -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#pragma interface
#include "CISPos.h"
#include "CNavTelegram.h"

struct SNavPositionInfo {
    enum { DeadReckoning = 6 };

    char m_0;
    char m_state;
    int m_latitude;
    int m_longitude;
    short m_heading;
    int m_distance;
    short m_speed;
    char m_22[22];
    CISPosPoint m_offRoad;
    char m_52[26];
    char m_quality;
    int m_80;
    int m_way;
    char m_isReverse;
    int m_offset;
    char m_96[348];
    CISPosPoint m_position;
};

struct SNavPositionStatus {
    enum { OnRoad = 4 };

    int m_kind;
    char m_4[26];
    short m_altitude;
    short m_direction;
};

class INavPositionSource {
public:
    virtual const SNavPositionInfo *getInfo();
    virtual const SNavPositionStatus *getStatus();
    virtual CISPosFaltMan *getCandidates();
};

struct SNavTelegramAddress {
    int m_values[7];
};

class CNavPositionWriter {
public:
    void begin(const SNavTelegramAddress *address, char *buffer, int size) __asm__("FUN_093878f0");
    int finish() __asm__("FUN_09387980");
    void put(int value, int bits) { m_stream.put(value, bits); }

private:
    char *m_buffer;
    int m_size;
    CNavBitStream m_stream;
};

class CNavPositionTelegram {
public:
    int encode(char *buffer, int size) __asm__("FUN_08f33fb4");

private:
    enum { MaxCandidates = 4 };

    int m_0;
    SNavTelegramAddress m_address;
    INavPositionSource *m_source;
    CNavPositionWriter m_writer;
};

int CNavPositionTelegram::encode(char *buffer, int size)
{
    CNavPositionWriter *writer = &m_writer;
    writer->begin(&m_address, buffer, size);
    int kind = 115;
    const SNavPositionInfo *info = m_source->getInfo();
    const SNavPositionStatus *status = m_source->getStatus();
    if (info->m_state != SNavPositionInfo::DeadReckoning)
        kind = 117;
    m_writer.put(16, 7);
    m_writer.put(info->m_position.m_x, 28);
    m_writer.put(info->m_position.m_y, 28);
    m_writer.put(status->m_direction, 14);
    m_writer.put(status->m_altitude, 14);
    m_writer.put(info->m_distance, 28);
    m_writer.put(17, 7);
    m_writer.put(info->m_heading, 7);
    m_writer.put(info->m_speed, 7);
    m_writer.put(info->m_longitude, 21);
    m_writer.put(info->m_latitude, 21);
    m_writer.put(19, 7);
    m_writer.put(info->m_quality, 7);
    m_writer.put(kind, 7);
    int count = 0;
    CISPosFaltMan *candidates = m_source->getCandidates();
    if (candidates) {
        int i = 0;
        if (i < candidates->m_amount) {
            CISPosFalt *const *next = candidates->m_order.m_falts;
            do {
                CISPosFalt *falt = *next++;
                if (falt->m_state == CISPosFalt::State_50)
                    continue;
                m_writer.put(18, 7);
                m_writer.put(falt->m_index, 7);
                m_writer.put(falt->m_state, 7);
                m_writer.put(falt->m_match.m_mean, 14);
                m_writer.put(falt->getPath()->getTwid().getVid(), 32);
                writer->put(falt->getPath()->getTwid().isReverse() == 0, 1);
                m_writer.put(static_cast<int>(falt->m_offset + 0.5f), 16);
                m_writer.put(reinterpret_cast<const CISPosPoint &>(falt->m_position).m_x, 28);
                m_writer.put(reinterpret_cast<const CISPosPoint &>(falt->m_position).m_y, 28);
                count++;
                if (count > MaxCandidates)
                    break;
            } while (++i < candidates->m_amount);
        }
        count = 0;
    } else if (status->m_kind == SNavPositionStatus::OnRoad) {
        m_writer.put(18, 7);
        m_writer.put(0, 7);
        m_writer.put(52, 7);
        m_writer.put(0, 14);
        m_writer.put(info->m_way, 32);
        m_writer.put(info->m_isReverse, 1);
        m_writer.put(info->m_offset, 16);
        m_writer.put(info->m_offRoad.m_x, 28);
        m_writer.put(info->m_offRoad.m_y, 28);
    }
    return m_writer.finish();
}
