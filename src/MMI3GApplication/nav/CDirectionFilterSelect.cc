/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x08049910 */
#include "CWhereAmICandidates.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);

class CSegmentTypes {
public:
    void read(unsigned segment, short options) __asm__("FUN_082265c0");
    int find(int type) __asm__("FUN_08226684");

private:
    int m_data[69];
};

class CDirectionFilter {
public:
    void select(const SCandidate *candidate) __asm__("FUN_0820e9d4");

private:
    int m_0[200];
    CSegmentTypes m_types;
    short m_options;
    int m_mode;
    int m_type;
    int m_1088;
    SCandidate m_candidate;
    int m_found;
};

void CDirectionFilter::select(const SCandidate *candidate)
{
    m_types.read(candidate->m_segment, m_options);
    memcpy(&m_candidate, candidate, sizeof(SCandidate));
    m_found = m_types.find(m_type);
}
