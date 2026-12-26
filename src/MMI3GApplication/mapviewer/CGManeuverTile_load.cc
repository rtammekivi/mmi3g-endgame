/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CGManeuverStreetC1Ev=0x08d57904 _ZN18CGManeuverElementsC1Ev=0x0833fb94 _ZN18CGManeuverElementsD1Ev=0x0833fb48 _ZN17CGManeuverElementC1Eihh=0x0833f9b8 _ZN17CGManeuverElementD1Ev=0x0833fa22 _ZN11CGRGSParserC1Ev=0x080d0e08 _ZN11CGRGSParserD1Ev=0x080d0db4 _ZN7CHBListI16CGManeuverSymbolEixEi=0x080d0ec4 _Znaj=0x0807e760 _ZdlPv=0x0807e414 memcpy=0x08049910 */
#include "CGArrayReader.h"
#include "CGIZManeuverArray.h"
#include "CGManeuverTile.h"
#include "CHBList.h"
#include "CHBTrace.h"

class CGManeuverElement {
public:
    CGManeuverElement(int type, unsigned char angle, unsigned char attributes);
    ~CGManeuverElement();

private:
    int m_type;
    unsigned char m_angle;
    unsigned char m_attributes;
};

class CGManeuverElements {
public:
    CGManeuverElements();
    ~CGManeuverElements();
    CGManeuverElements &append(const CGManeuverElement &element) __asm__("FUN_083403f0");

private:
    int m_0[6];
};

struct CGManeuverPosition {
    int m_longitude;
    int m_latitude;
    int m_altitude;
};

template <> CGManeuverSymbol &CHBList<CGManeuverSymbol>::operator[](int i);

class CGRGSParser {
public:
    CGRGSParser();
    ~CGRGSParser();
    void parse(const CGManeuverElements &elements) __asm__("FUN_080cf610");
    void createSymbols(unsigned count) __asm__("FUN_080d11dc");
    CGManeuverSymbol &symbol(int index) { return m_symbols[index]; }
    void setLaneForks(int usesLaneForks) { m_usesLaneForks = usesLaneForks; }
    void setAllRoads(int showsAllRoads) { m_showsAllRoads = showsAllRoads; }

private:
    int m_vtable;
    CHBList<CGManeuverSymbol> m_symbols;
    int m_38[(176 - 4 - sizeof(CHBList<CGManeuverSymbol>)) / 4];
    int m_showsAllRoads;
    int m_rotatesEntry;
    int m_184;
    int m_usesLaneForks;
    int m_192[63];
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int convertPosition(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08ca85c4");

extern const CHBTraceInfo traceLoad __asm__("d_09d0f3c4");
extern const char s_file[] __asm__("s_0983a58c");
extern const char s_points[] __asm__("s_0983aabc");
extern const char s_point[] __asm__("s_0983aad4");
extern const char s_vectors[] __asm__("s_0983aae8");
extern const char s_nextManeuver[] __asm__("s_0983ab10");
extern const char s_element[] __asm__("s_0983ab3c");
extern const char s_symbol[] __asm__("s_0983ab64");
extern const char s_unknownChunk[] __asm__("s_0983ab98");

int CGManeuverTile::load(CGArrayReader &reader, const CGManeuver *maneuvers, unsigned amount, int isCombined)
{
    enum { Points = 1, Streets = 2, Header = 3, Lanes = 4, Symbols = 5, Path = 6 };
    enum { MaximumChunks = 9, NoNode = 0xffff };

    CHBTrace trace(&traceLoad);
    clear();
    int hasNoManeuvers = maneuvers == 0;
    int isEmpty = amount == 0;
    if (hasNoManeuvers | isEmpty)
        return 0;
    int isValid = 1;
    for (unsigned char i = 0; i < amount; i++) {
        m_maneuvers[i] = maneuvers[i].m_id;
        m_58[i] = maneuvers[i].m_flags >> 8 & 1;
        m_isHighway[i] = maneuvers[i].kind() == CGManeuver::Roundabout;
    }
    m_maneuverAmount = amount;
    if (maneuvers[0].kind() == CGManeuver::TurnLeft)
        m_kinds[0] = 0;
    else if (maneuvers[0].kind() == CGManeuver::TurnRight)
        m_kinds[0] = 1;
    if (m_maneuverAmount == 2) {
        if (maneuvers[1].kind() == CGManeuver::TurnLeft)
            m_kinds[1] = 0;
        else if (maneuvers[1].kind() == CGManeuver::TurnRight)
            m_kinds[1] = 1;
    }
    int chunks = MaximumChunks;
    while (chunks > 0 && reader.hasMore() && isValid) {
        const int type = reader.readUnsignedShort();
        switch (type) {
        case Points: {
            trace.info(s_points);
            reader.readUnsigned();
            const int count = reader.readUnsignedShort();
            if (count) {
                m_nodes = new CGManeuverNode[count];
                m_nodeAmount = m_nodes ? count : 0;
            }
            if (!m_nodes) {
                isValid = 0;
            } else {
                for (int i = 0; i < count; i++) {
                    m_nodes[i].m_x = reader.readShort();
                    m_nodes[i].m_y = reader.readShort();
                    m_nodes[i].m_z = reader.readSignedByte();
                    trace.info(s_point, m_nodes[i].m_x, m_nodes[i].m_y, m_nodes[i].m_z);
                }
            }
            break;
        }
        case Streets: {
            reader.readUnsigned();
            const int count = reader.readUnsignedShort();
            if (count) {
                m_streets = new CGManeuverStreet[count];
                m_streetAmount = m_streets ? count : 0;
            }
            trace.info(s_vectors, count);
            if (!m_streets) {
                isValid = 0;
            } else {
                int i = 0;
                unsigned maneuver = 0;
                int starts = 0;
                m_streetCount = 0;
                for (; i < count; i++) {
                    CGManeuverStreet street;
                    street.m_firstNode = reader.readUnsignedShort();
                    street.m_lastNode = reader.readUnsignedShort();
                    street.m_segmentTile = reader.readUnsignedShort();
                    street.m_segment = reader.readUnsigned();
                    street.m_flags.m_flags = reader.readUnsigned();
                    if (street.m_firstNode == NoNode)
                        street.m_firstNode = 0;
                    if (street.m_lastNode == NoNode)
                        street.m_lastNode = 0;
                    if (street.roadClass() == 0 || street.roadClass() == 1 || street.roadClass() == 2 || street.type() == 5) {
                        street.m_1e_2 = 1;
                        street.m_1e_3 = 1;
                    }
                    int hasEnd = 0;
                    if (street.m_isManeuverStart) {
                        if (maneuver < ManeuverAmount) {
                            if (street.m_isManeuverEnd) {
                                m_endStreets[maneuver] = i;
                                hasEnd = 1;
                                m_ec++;
                            }
                            m_startStreets[maneuver] = i;
                        }
                        m_c0++;
                        maneuver++;
                        starts++;
                    }
                    if (street.m_isManeuverExit) {
                        if ((unsigned)(starts - 1) < ManeuverAmount)
                            m_startDirections[starts - 1] = i;
                    }
                    if (street.m_isManeuverEnd) {
                        if (!hasEnd) {
                            for (; maneuver < ManeuverAmount; maneuver++, starts++) {
                                if (m_kinds[maneuver] <= 1) {
                                    m_endStreets[maneuver] = i;
                                    m_ec++;
                                    break;
                                }
                            }
                        }
                    }
                    if (street.isLink() || street.isRamp())
                        m_streetCount = i;
                    street.m_nextAtFirst = reader.readUnsignedShort();
                    street.m_nextAtLast = reader.readUnsignedShort();
                    if (street.m_nextAtFirst >= count)
                        hbAssertFailed(616, s_file);
                    if (street.m_nextAtLast >= count)
                        hbAssertFailed(617, s_file);
                    if (street.m_nextAtFirst >= count || street.m_nextAtLast >= count) {
                        isValid = 0;
                        break;
                    }
                    street.m_10 = reader.readUnsignedShort();
                    street.m_streetType = 0;
                    m_streets[i] = street;
                }
            }
            break;
        }
        case Header: {
            reader.readUnsigned();
            const int kind = reader.readUnsignedShort();
            if (__builtin_expect(kind != 0 && kind != 9, 0))
                isValid = 0;
            chunks = reader.readUnsignedShort() + 1;
            m_48 = reader.readInt();
            m_4c = reader.readInt();
            CGManeuverPosition position;
            convertPosition(3, m_48, m_4c, 5, &position.m_longitude, &position.m_latitude);
            break;
        }
        case Lanes: {
            reader.readUnsigned();
            unsigned lane = 0;
            for (int i = reader.readUnsignedShort() - 1; i >= 0; i--) {
                const int street = reader.readUnsignedShort();
                int lanes = reader.readByte();
                if (street < m_streetAmount) {
                    m_streets[street].m_streetType = lanes;
                    m_streets[street].m_hasType = 1;
                    m_streets[street].m_firstLane = lane;
                }
                reader.readUnsignedShort();
                for (lanes--; lanes >= 0; lanes--) {
                    m_lanes.resize((unsigned short)(lane + 1));
                    CGIZIndex index;
                    index.m_value = reader.readUnsigned();
                    if (index.kind() == 2)
                        m_1c = 1;
                    m_lanes.set(lane, index);
                    lane++;
                }
            }
            break;
        }
        case Symbols: {
            unsigned char index = 0;
            reader.readUnsigned();
            CGRGSParser parser;
            parser.setAllRoads(1);
            parser.setLaneForks(1);
            while (index < m_maneuverAmount) {
                if (!reader.hasMore()) {
                    hbAssertFailed(793, s_file);
                    break;
                }
                const int maneuver = reader.readUnsignedShort();
                const unsigned count = reader.readUnsignedShort();
                trace.info(s_nextManeuver, maneuver, count);
                CGManeuverElements elements;
                for (unsigned i = 0; i < count; i++) {
                    const int type = reader.readByte();
                    const int angle = reader.readByte();
                    const int attributes = reader.readByte();
                    elements.append(CGManeuverElement(type, angle, attributes));
                    trace.info(s_element, type, angle, attributes);
                }
                parser.parse(elements);
                parser.createSymbols(1);
                m_symbols[index] = parser.symbol(0);
                m_symbols[index].m_24 = maneuver;
                trace.info(s_symbol, m_symbols[index].m_type, m_symbols[index].m_directions, m_symbols[index].m_24);
                index++;
            }
            if (isCombined) {
                if (m_symbols[0].m_type == 15 && m_symbols[1].m_type == 15) {
                    m_symbols[0].m_type = 34;
                    m_symbols[0].m_8[3] = (unsigned)m_symbols[0].m_8[3] >> 2;
                    if (m_symbols[1].m_8[3] & 0xffff0000)
                        m_symbols[0].m_8[3] |= 0x80000000;
                }
                if (m_symbols[0].m_type == 16 && m_symbols[1].m_type == 16) {
                    m_symbols[0].m_type = 35;
                    m_symbols[0].m_8[3] <<= 2;
                    if (m_symbols[1].m_8[3] & 0xffff)
                        m_symbols[0].m_8[3] |= 1;
                }
                if (m_symbols[0].m_type == 15 && m_symbols[1].m_type == 19 && m_symbols[1].side() == 1) {
                    m_symbols[0].m_type = 40;
                    m_symbols[0].m_8[3] = 0;
                    m_symbols[1].m_type = 0;
                }
                if (m_symbols[0].m_type == 16 && m_symbols[1].m_type == 19 && m_symbols[1].side() == 2) {
                    m_symbols[0].m_type = 41;
                    m_symbols[1].m_type = 0;
                    m_symbols[0].m_8[3] = 0;
                }
            }
            break;
        }
        case Path: {
            reader.readUnsigned();
            const int maneuver = reader.readUnsignedShort();
            const unsigned size = reader.readUnsignedShort();
            int path = 0;
            if (m_maneuvers[1] == maneuver)
                path = 1;
            if (m_paths[path]) {
                delete m_paths[path];
                m_paths[path] = 0;
                m_pathSizes[path] = 0;
            }
            if (size) {
                m_paths[path] = new CGManeuverPoint[size];
                if (m_paths[path])
                    m_pathSizes[path] = size;
            }
            if (m_paths) {
                for (unsigned i = 0; i < size; i++) {
                    m_paths[path][i].m_x = reader.readInt() - m_48;
                    m_paths[path][i].m_y = reader.readInt() - m_4c;
                    m_paths[path][i].m_8 = reader.readUnsignedShort();
                    m_paths[path][i].m_a = reader.readUnsignedShort();
                }
            }
            break;
        }
        default:
            trace.info(s_unknownChunk, type);
            reader.skip(reader.readUnsigned());
            break;
        }
        chunks--;
    }
    int i = m_streetAmount;
    if (m_streets) {
        while (--i >= 0) {
            if (m_streets[i].m_lastNode > m_nodeAmount || m_streets[i].m_firstNode > m_nodeAmount) {
                hbAssertFailed(926, s_file);
                isValid = 0;
                break;
            }
        }
    }
    if (m_48 >= -926354 && m_48 <= 129726 && m_4c <= 6822340 && m_4c > 5672583)
        m_4 = 0;
    if (m_48 >= -463690 && m_48 <= 87930 && m_4c <= 5672584 && m_4c > 5531191)
        m_4 = 0;
    if (m_streets) {
        for (unsigned i = 0; i < (unsigned)m_streetAmount; i++) {
            if (!m_streets[i].m_streetType)
                m_streets[i].m_streetType = m_streets[i].m_flags.direction();
            if (maneuvers->m_id == NoNode)
                m_streets[i].m_streetType = 2;
        }
    }
    if (m_streets) {
        if (isValid && m_maneuverAmount == 1 && (kind(0) == 0 || kind(0) == 1) && !m_endStreets[0] && m_streets[0].m_connection) {
            m_10[0] = 1;
            m_kinds[0] = 2;
        }
    }
    m_isLoaded = isValid;
    if (m_isLoaded)
        markRepeatedStreets();
    return m_isLoaded;
}
