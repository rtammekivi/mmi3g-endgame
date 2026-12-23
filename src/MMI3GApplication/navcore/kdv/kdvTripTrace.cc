/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: _ZN15CTmcTraceStreamC1EPvPcj=0x08269228 _ZN15CTmcTraceStream5writeEPK15CTmcTraceRecord=0x08f339e8 _ZN14CKdvTripRecordC1EPKvii=0x08f34490 _ZN14CKdvTripRecordD1Ev=0x08ed74ac */
#include "../../tmc/CTmcTraceStream.h"
#include "kdvTrace.h"

class CKdvTripRecord : public CTmcTraceRecord {
public:
    CKdvTripRecord(const void *trip, int size, int part);
    virtual ~CKdvTripRecord();
    int isDone() const __asm__("FUN_08ed7498");

private:
    char m_36[20];
};

void lockTrace() __asm__("FUN_08e886d8");
void unlockTrace() __asm__("FUN_08e88704");
void traceTripRecord(const void *trip, int unused, int size) __asm__("FUN_08ed74cc");

static inline int isEither(int first, int second)
{
    return first | second;
}

void traceTripRecord(const void *trip, int, int size)
{
    if (isEither(trip == 0, size == 0))
        return;
    if (navTraceEnabled(&traceKdv)) {
        char buffer[512];
        CTmcTraceStream stream(&traceKdv, buffer, sizeof buffer);
        CKdvTripRecord record(trip, size, 1);
        while (!record.isDone()) {
            stream.write(&record);
            lockTrace();
            unlockTrace();
        }
    }
}
