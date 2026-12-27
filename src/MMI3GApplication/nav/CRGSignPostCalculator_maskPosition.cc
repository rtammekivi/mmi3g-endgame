/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
#include "rgTrace.h"

struct SSignPostFlags {
    int m_flags[4];
    int m_10;
};

struct SSignPost {
    int m_0;
    int m_amount;
    char *m_positions;
};

struct CRGSignPostCalculator {
    char m_0[32912];
    void *m_route;
    SSignPostFlags m_flags;
    unsigned m_count;
    unsigned m_candidates;
    int m_matches;
    unsigned m_match;
};

enum { SignPostPositionSize = 8 };

int &flagAt(SSignPostFlags *flags, unsigned index) __asm__("FUN_082c32be");
SSignPost *signPostAt(CRGSignPostCalculator *self, unsigned index) __asm__("FUN_082c328c");
int isAt(CRGSignPostCalculator *self, const char *position, int x, int y) __asm__("FUN_082c331c");
int assertFailed(const char *condition, const char *file, int level, int line) __asm__("FUN_08e787bc");
void maskPosition(CRGSignPostCalculator *self, int x, int y, int way) __asm__("FUN_082c3368");

extern const char s_match[] __asm__("s_094675b8");
extern const char s_difference[] __asm__("s_094675f0");
extern const char s_file[] __asm__("s_0946761c");

void maskPosition(CRGSignPostCalculator *self, int x, int y, int way)
{
    SSignPostFlags flags = self->m_flags;
    unsigned masked = 0;
    int isMatched = 0;
    for (unsigned i = 0; i < self->m_count; i++) {
        if (flagAt(&self->m_flags, i))
            continue;
        SSignPost *post = signPostAt(self, i);
        if (post->m_amount <= self->m_matches) {
            flagAt(&flags, i) = 1;
            masked++;
            continue;
        }
        if (isAt(self, post->m_positions + self->m_matches * SignPostPositionSize, x, y)) {
            isMatched = 1;
            self->m_match = i;
            self->m_matches++;
            rgTrace(&traceInfo, s_match, x, y, way);
        } else {
            flagAt(&flags, i) = 1;
            masked++;
        }
    }
    if (isMatched) {
        if (!(masked < self->m_candidates))
            assertFailed(s_difference, s_file, 0, 116);
        self->m_candidates -= masked;
        self->m_flags = flags;
    }
}
