/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _ZN12CRBDiagBlockC2EPKciS1_=0x093ac814 _ZN13CRBDiagSelectC1EiiiPKiiPKcS3_=0x093af108 _ZTV13CRBDiagSelect=0x09a259d8 */
#include "CRBDiagSelect.h"

extern const char textSelect[] __asm__("s_09a25a18");

CRBDiagSelect::CRBDiagSelect(int first, int second, int count, const int *positions, int period, const char *name, const char *processor)
    : CRBDiagBlock(name ? name : textSelect, 2, processor)
    , m_first(first)
    , m_second(second)
    , m_count(count)
    , m_positions(0)
    , m_period(period)
    , m_largest(0)
{
    if (positions) {
        m_positions = new int[m_count];
        for (int i = 0; i < m_count; i++) {
            m_positions[i] = positions[i];
            if (m_positions[i] > m_largest)
                m_largest = m_positions[i];
        }
    }
}
