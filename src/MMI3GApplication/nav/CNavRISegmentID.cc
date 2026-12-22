/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN15CNavRISegmentIDC1Ev=0x081b02d4 */
#include "CHBTrace.h"

class CMostPayload;

extern const CHBTraceInfo segmentTrace __asm__("d_09a75d9c");
extern const char readErrorMessage[] __asm__("s_094091f8");

class CHBByteReader {
public:
    CHBByteReader(const CMostPayload &payload);
    ~CHBByteReader();
    void read(int &value) __asm__("FUN_08df0f34");
    int isReadErr() const { return m_error; }

private:
    int m_0[2];
    int m_error;
};

class CNavRISegmentID {
public:
    CNavRISegmentID();
    int operator==(const CNavRISegmentID &other) const __asm__("FUN_081b029c");
    int readFromStream(const CMostPayload &payload) __asm__("FUN_081b04b4");

private:
    int m_0;
    int m_ids[4];
};

int CNavRISegmentID::operator==(const CNavRISegmentID &other) const
{
    bool equal = true;
    if (this != &other) {
        for (int i = 0; i < 4 && equal; i++) {
            if (m_ids[i] != other.m_ids[i])
                equal = 0;
        }
    }
    return equal;
}

CNavRISegmentID::CNavRISegmentID()
{
    for (int i = 0; i < 4; i++)
        m_ids[i] = 0;
}

int CNavRISegmentID::readFromStream(const CMostPayload &payload)
{
    int ok = 1;
    CHBTrace trace(&segmentTrace);
    CHBByteReader reader(payload);
    for (int i = 0; i < 4; i++)
        reader.read(m_ids[i]);
    if (reader.isReadErr()) {
        trace.info(readErrorMessage);
        ok = 0;
    }
    return ok;
}
