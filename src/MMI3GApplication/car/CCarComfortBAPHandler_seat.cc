/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSeat __asm__("d_09cfdf30");
extern const char sSeatRecord[] __asm__("s_0966dc48");
extern const char sSeatError[] __asm__("s_0966dc78");

struct SBits;

int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *seatBits(const void *element) __asm__("FUN_0809baa4");

class DSICarComfortListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void updateSeatMemoryMode(const int &mode);
    virtual void updateSeatEasyEntryFront(int on);
    virtual void updateSeatEasyEntryRear(int on);
    virtual void updateSeatMirrorLowering(int on);
    virtual void updateSeatRemoteKey(int on);
    virtual void updateSeatBeltRear(int on);
    virtual void updateSeatBeltDriver(int on);
    virtual void updateSeatBeltCoDriver(int on);
    virtual void updateSeatCodriverSettings(const int &state);
    virtual void updateSeatSpecialPosition(const int &position);
    virtual void updateSeatCodriverFromRear(int on);

    void setAttributeValid(int attribute) __asm__("FUN_0914c9ac");

    char m_pad4[0x6c - 4];
    int m_seatCapabilities[8];
    char m_pad8c[0xbc - 0x8c];
    int m_seatSpecialPositions[8];
};

class CCarComfortModel;

char *seatRecord(CCarComfortModel *model) __asm__("FUN_091e45ba");

class CCarComfortBAPHandler {
public:
    void processStatusSeat(int pos, int error) __asm__("FUN_088551e4");
    int handleZone(const unsigned char *which, unsigned char e) __asm__("FUN_08854994");
    int dispatchZone(const unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_088550f0");
    int rearSeats() __asm__("FUN_08854a00");
    int dispatchSeat(char *rec, unsigned int idx);

    char m_pad0[32];
    DSICarComfortListener *m_listener;
    char m_pad36[8];
    CCarComfortModel *m_model;
    char m_pad48[12];
    int m_seatReceived;
    char m_pad64[3];
    unsigned char m_seat;
};

inline int CCarComfortBAPHandler::dispatchSeat(char *rec, unsigned int idx)
{
    const SBits *bits = seatBits(rec + 0x1ac);
    unsigned char e = propByte(rec + 0x1f0);
    return dispatchZone(&m_seat, idx, bits, e);
}

static inline int isSeatCapsPos(int pos)
{
    return (unsigned int)(pos + 1) <= 3 || pos == 4;
}

static inline int isEitherPos(int pos, int a, int b)
{
    return pos == a || pos == b;
}

void CCarComfortBAPHandler::processStatusSeat(int pos, int error)
{
    CHBTrace trace(&traceSeat);
    if (error == 0) {
        char *rec = seatRecord(m_model);
        trace.info(sSeatRecord, pos);
        m_seatReceived = 1;
        int state = propByte(rec + 0x1f0);
        handleZone(&m_seat, state);
        if (m_listener) {
            if (isSeatCapsPos(pos) || isEitherPos(pos, 5, 6)) {
                int *caps = m_listener->m_seatCapabilities;
                if (propByte(rec + 0x238) & 1)
                    caps[0] = dispatchSeat(rec, 24);
                else
                    caps[0] = 0;
                if ((unsigned int)propByte(rec + 0x238) >> 1 & 1)
                    caps[1] = dispatchSeat(rec, 26);
                else
                    caps[1] = 0;
                if (((unsigned int)propByte(rec + 0x208) >> 1 & 1) && caps[0])
                    caps[2] = dispatchSeat(rec, 27);
                else
                    caps[2] = 0;
                caps[3] = 0;
                if ((propByte(rec + 0x208) & 1) && caps[0])
                    caps[4] = dispatchSeat(rec, 27);
                else
                    caps[4] = 0;
                if ((unsigned int)propByte(rec + 0x208) >> 2 & 1)
                    caps[5] = dispatchSeat(rec, 26);
                else
                    caps[5] = 0;
                int rear = rearSeats();
                if (rear) {
                    caps[6] = 0;
                    caps[7] = dispatchSeat(rec, 26);
                } else {
                    const SBits *bits = seatBits(rec + 0x1ac);
                    unsigned char e = propByte(rec + 0x1f0);
                    caps[6] = dispatchZone(&m_seat, 26, bits, e);
                    caps[7] = 0;
                }
                m_listener->setAttributeValid(0xc0000000);
            }
            if (isEitherPos(pos, -1, 6)) {
                if (propByte(rec + 0x268) == 0)
                    m_listener->updateSeatCodriverSettings(2);
                else
                    m_listener->updateSeatCodriverSettings(1);
            }
            if (isEitherPos(pos, -1, 5)) {
                if (propByte(rec + 0x250) == 0)
                    m_listener->updateSeatCodriverFromRear(0);
                else
                    m_listener->updateSeatCodriverFromRear(1);
            }
            if (isEitherPos(pos, -1, 7)) {
                int position = 0;
                if (propByte(rec + 0x280) & 1)
                    position = 1;
                else if ((unsigned int)propByte(rec + 0x280) >> 1 & 1)
                    position = 2;
                else if ((unsigned int)propByte(rec + 0x280) >> 2 & 1)
                    position = 3;
                else if ((unsigned int)propByte(rec + 0x280) >> 3 & 1)
                    position = 4;
                m_listener->updateSeatSpecialPosition(position);
            }
            if (pos == -1) {
                int *positions = m_listener->m_seatSpecialPositions;
                positions[0] = 0;
                positions[1] = 0;
                positions[2] = 0;
                positions[3] = 0;
                positions[4] = 1;
                positions[5] = 1;
                positions[6] = 1;
                positions[7] = 1;
                m_listener->setAttributeValid(0xc000000d);
            }
            if (isEitherPos(pos, -1, 2)) {
                if ((unsigned char)propByte(rec + 0x328) == 1)
                    m_listener->updateSeatMemoryMode(3);
                else if ((unsigned char)propByte(rec + 0x328) == 2)
                    m_listener->updateSeatMemoryMode(1);
                else
                    m_listener->updateSeatMemoryMode(0);
            }
            if (isEitherPos(pos, -1, 8)) {
                while (false) {
                }
                int on = propByte(rec + 0x298) != 0;
                m_listener->updateSeatEasyEntryFront(on);
            }
            if (isEitherPos(pos, -1, 9)) {
                while (false) {
                }
                int on = propByte(rec + 0x2b0) != 0;
                m_listener->updateSeatEasyEntryRear(on);
            }
            if (isEitherPos(pos, -1, 11)) {
                while (false) {
                }
                int on = propByte(rec + 0x2e0) != 0;
                m_listener->updateSeatRemoteKey(on);
            }
            if (isEitherPos(pos, -1, 12)) {
                while (false) {
                }
                int on = propByte(rec + 0x2f8) != 0;
                m_listener->updateSeatMirrorLowering(on);
            }
            if (isEitherPos(pos, -1, 10)) {
                int driver = (propByte(rec + 0x2c8) & 1) ? 1 : 0;
                m_listener->updateSeatBeltDriver(driver);
                int coDriver = ((unsigned int)propByte(rec + 0x2c8) >> 1 & 1) ? 1 : 0;
                m_listener->updateSeatBeltCoDriver(coDriver);
                int rear = ((unsigned int)propByte(rec + 0x2c8) >> 2 & 1) ? 1 : 0;
                m_listener->updateSeatBeltRear(rear);
            }
        }
    } else {
        trace.warning(sSeatError, pos);
    }
}
