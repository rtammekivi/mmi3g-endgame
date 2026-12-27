/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9CHBXimRunIhE4takeEv=0x09243e38 _ZN9CHBXimRunIhE4nextEv=0x09242568 _ZN9CHBXimRunIhE4skipEj=0x092425b4 _ZN20CHBMaskedAlphaStreamC2EP14CHBAlphaStream=0x09243f88 _ZN20CHBNibbleAlphaStreamC2EP14CHBAlphaStream=0x09243ef4 _ZN17CHBXimAlphaStreamC1EPKhP14CHBAlphaStream=0x0924385c _ZN23CHBXimNibbleAlphaStreamC1EPKhP14CHBAlphaStream=0x09243be0 _ZTV17CHBXimAlphaStream=0x099f04d0 _ZTV23CHBXimNibbleAlphaStream=0x099f04e8 */
#include "CHBXimStreams.h"

extern unsigned nibbleAlpha[] __asm__("d_099f0518");

static inline int isMasked(const CHBAlphaStream *mask)
{
    return mask != 0;
}

CHBXimAlphaStream::CHBXimAlphaStream(const unsigned char *data, CHBAlphaStream *mask) : CHBMaskedAlphaStream(mask), m_run(data)
{
}

CHBXimNibbleAlphaStream::CHBXimNibbleAlphaStream(const unsigned char *data, CHBAlphaStream *mask)
    : CHBNibbleAlphaStream(mask), m_run(data)
{
}

void CHBXimAlphaStream::read(unsigned *out, unsigned count, unsigned opaque)
{
    if (out) {
        unsigned transparent = opaque;
        if (isMasked(m_mask))
            transparent = 0;
        unsigned *next = out;
        unsigned left = count;
        while (left) {
            unsigned length = m_run.count();
            if (length > left)
                length = left;
            unsigned *end = next + length;
            if (m_run.m_state == XIM_RUN_LITERAL) {
                const unsigned char *data = m_run.data();
                for (; next != end; data++) {
                    unsigned value = *data;
                    if (!value)
                        *next = transparent;
                    else
                        *next = value;
                    next++;
                }
            } else {
                unsigned value = m_run.value();
                if (!value)
                    value = transparent;
                while (next != end)
                    *next++ = value;
            }
            m_run.skip(length);
            left -= length;
        }
        CHBMaskedAlphaStream::read(out, count, opaque);
    }
}

static inline int isBoth(int a, int b)
{
    return a & b;
}

unsigned CHBXimNibbleAlphaStream::fill(unsigned *out, unsigned count, unsigned opaque, unsigned bytes, unsigned packed)
{
    if (out) {
        unsigned high = nibbleAlpha[(packed >> 4) & 15];
        if (!high)
            high = opaque;
        unsigned low = nibbleAlpha[packed & 15];
        if (!low)
            low = opaque;
        while (isBoth(count > 1, bytes != 0)) {
            *out++ = high;
            *out++ = low;
            count -= 2;
            bytes--;
        }
        if (isBoth(bytes != 0, count != 0)) {
            *out = high;
            m_pending = nibbleAlpha[packed & 15];
            count--;
        }
    }
    return count;
}

unsigned CHBXimNibbleAlphaStream::unpack(unsigned *out, unsigned count, unsigned opaque, unsigned bytes, const unsigned char *data)
{
    if (isBoth(data != 0, out != 0)) {
        unsigned *table = nibbleAlpha;
        unsigned high;
        while (isBoth(count > 1, bytes != 0)) {
            unsigned packed = *data;
            high = table[(packed >> 4) & 15];
            if (!high)
                high = opaque;
            unsigned low = table[packed & 15];
            data++;
            if (!low)
                low = opaque;
            *out++ = high;
            *out++ = low;
            count -= 2;
            bytes--;
        }
        if (isBoth(bytes != 0, count != 0)) {
            high = table[(*data >> 4) & 15];
            if (!high)
                high = opaque;
            *out = high;
            m_pending = table[*data & 15];
            count--;
        }
    }
    return count;
}

void CHBXimNibbleAlphaStream::read(unsigned *out, unsigned count, unsigned opaque)
{
    if (out) {
        unsigned transparent = opaque;
        if (isMasked(m_mask))
            transparent = 0;
        unsigned *next = out;
        unsigned left = count;
        if (left && (hasPending() & 1)) {
            if (!m_pending)
                m_pending = transparent;
            *next++ = m_pending;
            m_pending = -1;
            left--;
        }
        while (left) {
            unsigned bytes = m_run.count();
            unsigned before = left;
            if (bytes * 2 > left)
                bytes = (left + 1) >> 1;
            if (m_run.m_state == XIM_RUN_LITERAL)
                left = unpack(next, left, transparent, bytes, m_run.data());
            else
                left = fill(next, left, transparent, bytes, m_run.value());
            m_run.skip(bytes);
            next += before - left;
        }
        CHBMaskedAlphaStream::read(out, count, opaque);
    }
}

void CHBXimNibbleAlphaStream::skip(unsigned count)
{
    CHBMaskedAlphaStream::skip(count);
    unsigned left = count;
    if (left && m_pending >= 0) {
        left = count - 1;
        m_pending = -1;
    }
    m_run.skip(left >> 1);
    if (left & 1)
        m_pending = nibbleAlpha[m_run.take() & 15];
}
