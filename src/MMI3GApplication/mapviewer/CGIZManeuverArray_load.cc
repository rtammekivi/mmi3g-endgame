/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CGTileDataC1EPKvi=0x08d2f8f0 */
#include "CGIZManeuverArray.h"
#include "CHBTrace.h"

class CHBByteArray {
public:
    const unsigned char *data() const __asm__("FUN_0807d964");
    int size() const { return m_size; }

private:
    int m_0[4];
    int m_size;
};

class CGTileData {
public:
    CGTileData(const void *data, int size);
    unsigned short readShort() __asm__("FUN_08d2f984");
    int readInt() __asm__("FUN_08d2fa2c");

private:
    int m_0[3];
};

extern const CHBTraceInfo traceLoad __asm__("d_09d0f358");
extern const char s_maneuver[] __asm__("s_0983a040");
extern const char s_combined[] __asm__("s_0983a06c");

void CGIZManeuverArray::load(const CHBByteArray &data)
{
    CHBTrace trace(&traceLoad);
    m_count = 0;
    int size = data.size();
    CGTileData stream(data.data(), size);
    unsigned count = stream.readInt();
    if (count) {
        if (count > Capacity)
            count = Capacity;
        for (unsigned i = 0; i < count; i++) {
            CGManeuver &maneuver = m_maneuvers[i];
            maneuver.m_id = stream.readShort();
            maneuver.m_positions[0].m_y = stream.readInt();
            maneuver.m_positions[0].m_x = stream.readInt();
            stream.readInt();
            stream.readInt();
            maneuver.m_positions[1].m_y = stream.readInt();
            maneuver.m_positions[1].m_x = stream.readInt();
            maneuver.m_positions[2].m_y = stream.readInt();
            maneuver.m_positions[2].m_x = stream.readInt();
            maneuver.m_positions[3].m_y = stream.readInt();
            maneuver.m_positions[3].m_x = stream.readInt();
            maneuver.m_2c = stream.readShort();
            maneuver.m_24 = stream.readShort();
            maneuver.m_distanceToNext = stream.readInt();
            maneuver.m_flags = stream.readInt();
            trace.info(s_maneuver, i, maneuver.m_id, maneuver.m_distanceToNext, maneuver.m_flags & 7);
            trace.info(s_combined, (maneuver.m_flags >> 3) & 1, (maneuver.m_flags >> 4) & 1);
        }
        m_count = count;
    }
}
