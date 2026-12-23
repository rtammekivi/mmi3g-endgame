#include "sse.h"

int mem_scratch(SseMem *const m, const int size, const int count, void **const out)
{
    int ret = 0;

    if (m == 0 || out == 0)
        ret = 0x101;
    else {
        const unsigned n = size * count;

        *out = 0;
        if (m->f0c == 0) {
            ret = mem_alloc(m, size, count, out);
            m->total -= (n + 7) & ~7;
            m->f1c += n;
            if (n > m->f14)
                m->f14 = n;
        } else {
            if ((unsigned)m->f1c < n)
                ret = 0x100;
            else
                *out = m->f0c;
            if (n > m->f14)
                m->f14 = n;
        }
        m->f18 += n;
    }
    return ret;
}
