/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN22CGdbElementPointReaderC1EPK14SGdbTileHeader=0x092533f0 _ZN22CGdbElementPointReaderD1Ev=0x09250d14 */
#include "CGdbTileAccessor.h"

extern const CGnTraceContext tracePoints __asm__("d_099f3c24");
extern const CGnTraceContext traceNextPoint __asm__("d_099f3c30");
extern const CGnTraceContext traceTriangleEdge __asm__("d_099f3c3c");
extern const CGnTraceContext tracePointsType __asm__("d_099f3c48");
extern const char s_elementInRange[] __asm__("s_099f3644");
extern const char s_elementOutOfRange[] __asm__("s_099f3668");
extern const char s_success[] __asm__("s_099f37dc");
extern const char s_invalidAccess[] __asm__("s_099f37e4");
extern const char s_false[] __asm__("s_099f35e0");
extern const char s_notImplemented[] __asm__("s_099f3808");

class CGdbElementPointReader {
public:
    CGdbElementPointReader(const SGdbTileHeader *header);
    ~CGdbElementPointReader();
    void open(const SGdbTileElement *element) __asm__("FUN_09253294");
    void skipPoints(int count) __asm__("FUN_092515d4");
    int nextRawPoint(int &x, int &y) __asm__("FUN_09251290");
    int nextPoint(int &x, int &y) __asm__("FUN_0925113c");
    int getEdge() const __asm__("FUN_09251ce0");
    int isStart() const { return m_state <= 4; }

    short getAngle() const { return m_angle; }

    int m_0[28];
    short m_112;
    short m_angle;
    int m_firstEdge;
    int m_secondEdge;
    int m_124[2];
    int m_state;
    int m_136[2];
};

typedef int (CGdbElementPointReader::*PointMethod)(int &x, int &y);
typedef int (*PointFunction)(void *reader, int &x, int &y);

union UPointFunction {
    PointMethod m_method;
    struct {
        int m_address;
        int m_offset;
    };
};

extern const PointMethod nextRawPoint __asm__("d_099f37cc");
extern const PointMethod nextPoint __asm__("d_099f37d4");

inline int isVirtualFunction(int address)
{
    return address & 1;
}

#define READ_POINT(isVirtual, reader, next, x, y) \
    (*(isVirtual ? *reinterpret_cast<PointFunction *>( \
                       *reinterpret_cast<char **>(reinterpret_cast<char *>(&reader) + next.m_offset) + next.m_address - 1) \
                 : reinterpret_cast<PointFunction>(next.m_address)))(reinterpret_cast<char *>(&reader) + next.m_offset, x, y)

unsigned CGdbTileAccessor::copyPoints(unsigned elementIndex, unsigned short first, int isRaw,
                                      IPointsReceiver &receiver) const
{
    unsigned short count = 0;
    if (elementIndex >= m_numberOfElements) {
        GN_LIGHT_ASSERT(false, &tracePoints, GnError, 481, s_elementInRange,
                        (s_elementOutOfRange, elementIndex, m_numberOfElements));
        return count;
    }
    int x;
    int y;
    const SGdbTileElement *element = m_elements->getElement(elementIndex);
    switch (element->m_type) {
    case GdbPoint:
        x = element->left();
        y = element->bottom();
        if (isRaw) {
            x = (x - m_tile->m_left) >> m_tile->m_shift;
            y = (y - m_tile->m_bottom) >> m_tile->m_shift;
        }
        if (receiver.addPoint(0, x, y, static_cast<short>(0)))
            count = 1;
        break;
    case GdbWay:
        if (first < element->m_numberOfPoints) {
            CGdbElementPointReader reader(m_tile);
            reader.open(element);
            if (first)
                reader.skipPoints(first);
            if (isRaw) {
                while (reader.nextRawPoint(x, y) &&
                       receiver.addPoint(first + count, x, y, reader.getAngle()))
                    count++;
            } else {
                while (reader.nextPoint(x, y) &&
                       receiver.addPoint(first + count, x, y, reader.getAngle()))
                    count++;
            }
        }
        break;
    case GdbArea:
        if (first < element->m_numberOfPoints) {
            UPointFunction next = {isRaw ? nextRawPoint : nextPoint};
            CGdbElementPointReader reader(m_tile);
            reader.open(element);
            if (first)
                reader.skipPoints(first);
            if (element->getAreaAttributes() >> 6 & 1) {
                int isStart = reader.isStart();
                int isVirtual;
                while (isVirtual = next.m_address & 1, READ_POINT(isVirtual, reader, next, x, y)) {
                    unsigned short edges = reader.m_secondEdge ? 128 : 0;
                    unsigned short flags = edges;
                    if (isStart) {
                        int nextX;
                        int nextY;
                        int success = READ_POINT(isVirtual, reader, next, nextX, nextY);
                        GN_LIGHT_ASSERT(success, &traceNextPoint, GnError, 552, s_success, (s_invalidAccess));
                        if (success) {
                            switch (reader.getEdge()) {
                            case 1:
                                flags = edges | 1;
                                break;
                            case 2:
                                flags = edges | 2;
                                break;
                            case 3:
                                flags = edges | 4;
                                break;
                            default:
                                GN_LIGHT_ASSERT(false, &traceTriangleEdge, GnWarning, 567, s_false,
                                                (s_notImplemented));
                                break;
                            }
                        } else {
                            flags = edges | 4;
                        }
                        if (!receiver.addPoint(first + count, x, y, flags))
                            break;
                        count++;
                        if (!success)
                            break;
                        x = nextX;
                        y = nextY;
                        flags = reader.m_secondEdge ? 128 : 0;
                    }
                    if (!receiver.addPoint(first + count, x, y, flags))
                        break;
                    count++;
                    isStart = reader.isStart();
                }
            } else {
                while (READ_POINT(isVirtualFunction(next.m_address), reader, next, x, y)) {
                    unsigned short flags = 0;
                    if (reader.m_secondEdge)
                        flags = 128;
                    if (reader.m_firstEdge)
                        flags |= 16;
                    if (!receiver.addPoint(first + count, x, y, flags))
                        break;
                    count++;
                }
            }
        }
        break;
    default:
        GN_LIGHT_ASSERT(false, &tracePointsType, GnWarning, 645, s_false, (s_notImplemented));
        break;
    }
    return count;
}
