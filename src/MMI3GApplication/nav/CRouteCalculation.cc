/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const CNavTraceChannel calculationTrace __asm__("d_09b9e7a4");
extern const char s_wayError[] __asm__("s_09424414");

struct CCalculationInput {
    int m_header[1040];
    int m_source;
    int m_values[6];
    int m_positions[1];
};

int isWayValid(int way) __asm__("FUN_0821c06c");
int getWayCount(int way) __asm__("FUN_0822a9c0");
void readPositions(int target, int *positions, int *count) __asm__("FUN_08222240");
int copySource(int source, int target) __asm__("FUN_0822896c");

class CMRDCalcWay {
public:
    int prepareCalculation(CCalculationInput *input, int way, int target) __asm__("FUN_0822e1cc");

private:
    int m_values[4];
    int m_target;
    int m_lastWay;
};

int CMRDCalcWay::prepareCalculation(CCalculationInput *input, int way, int target)
{
    if (!isWayValid(way)) {
        navTrace(calculationTrace, s_wayError);
        return 0;
    }
    int count = 0;
    readPositions(m_target, input->m_positions, &count);
    m_lastWay = getWayCount(way) - 1;
    copySource(input->m_source, target);
    return 1;
}
