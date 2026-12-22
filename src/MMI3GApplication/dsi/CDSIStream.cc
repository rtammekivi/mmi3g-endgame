/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN10CDSIVectorC2Eii=0x086ffdec _ZN10CDSIStreamC1Ei=0x08700aec _ZTV10CDSIStream=0x095d5c38 */
#include "CHBTrace.h"
#include "CDSIStream.h"

extern const CHBTraceInfo s_write __asm__("d_09cf614c");
extern const CHBTraceInfo s_read __asm__("d_09cf6158");
extern const char s_file[] __asm__("s_095d5c48");
extern const char s_headerGrow[] __asm__("s_095d5c58");
extern const char s_payloadGrow[] __asm__("s_095d5c90");
extern const char s_endGrow[] __asm__("s_095d5cc8");
extern const char s_format[] __asm__("s_095d5d00");
extern const char s_sendFailed[] __asm__("s_095d5d54");
extern const char s_noData[] __asm__("s_095d5d4c");
extern const char s_end[] __asm__("s_095d5d50");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

static inline int transferFailed(int n)
{
    return n == -1;
}

static inline int transferClosed(int n)
{
    return n == 0;
}

CDSIStream::CDSIStream(int size)
    : CDSIVector(size, 1), m_magic(0), m_version(VERSION), m_clientType(0), m_clientId(0), m_proxyType(0),
      m_stubType(0), m_stubId(0), m_asyncPriority(0), m_syncPriority(0), m_time(CDSIStreamState::now()),
      m_checksum(-1), m_payloadSize(0), m_state(100)
{
}

void CDSIStream::encodeAttribute(int id, const CHBString &value, int flags)
{
    putInt32(id);
    if (g_dsiError.get() != -1)
        return;
    putString(value);
    if (g_dsiError.get() != -1)
        return;
    putInt32(flags);
    if (g_dsiError.get() != -1)
        return;
}

CHBString CDSIStream::toString(bool withData) const
{
    CHBString result;
    result.format(s_format, m_stubId, m_state.m_state, m_clientType, m_clientId, m_proxyType, m_stubType,
                  m_asyncPriority, m_syncPriority, m_time, m_payloadSize);
    if (withData)
        result.append(CDSIVector::toString(true, true));
    else
        result.append(CHBString(s_noData));
    result.append(s_end);
    return result;
}

bool CDSIStream::read(CDSIIOStream *io)
{
    CHBTrace trace(&s_read);
    if (m_state.m_state != EMPTY && m_state.m_state != HEADER_READ && m_state.m_state != COMPLETE)
        hbAssertFailed(170, s_file);
    int state = m_state.m_state;
    int bytesLeft = m_4 - m_size;
    if (state == EMPTY) {
        int n = io->transfer(m_data + m_size, 4);
        if (transferFailed(n) | transferClosed(n)) {
            m_state.m_state = INVALID;
            g_dsiError.set(4);
            return true;
        }
        m_size += n;
        if (m_size <= 3)
            return false;
        m_magic = getInt16(0);
        if (m_magic != MAGIC) {
            m_state.m_state = INVALID;
            g_dsiError.set(5);
            return true;
        }
        m_version = getInt16(2);
        if (m_version != VERSION) {
            m_state.m_state = INVALID;
            g_dsiError.set(5);
            return true;
        }
        int required = headerSize() - m_size;
        if (bytesLeft < required) {
            trace.info(s_headerGrow, bytesLeft, required);
            grow(required);
            if (g_dsiError.get() != -1)
                hbAssertFailed(217, s_file);
        }
        n = io->transfer(m_data + m_size, required);
        if (transferFailed(n) | transferClosed(n)) {
            m_state.m_state = INVALID;
            g_dsiError.set(4);
            return true;
        }
        m_size += n;
        if (m_size < headerSize())
            return false;
        m_clientType = getInt16(4);
        m_clientId = getInt16(6);
        m_proxyType = getInt16(8);
        m_stubType = getInt16(10);
        m_stubId = getInt32(12);
        if (m_version == VERSION) {
            m_asyncPriority = getInt8(16);
            m_syncPriority = getInt8(17);
            m_time = getInt64(18);
            m_checksum = getInt16(26);
            m_payloadSize = getInt32(28);
        } else {
            m_payloadSize = getInt32(16);
        }
        m_state.m_state = HEADER_READ;
        return false;
    } else if (state == HEADER_READ) {
        int required = headerSize() + m_payloadSize - m_size;
        if (bytesLeft < required) {
            trace.info(s_payloadGrow, bytesLeft, required);
            grow(required);
            if (g_dsiError.get() != -1)
                hbAssertFailed(279, s_file);
        }
        int n = io->transfer(m_data + m_size, required);
        if (n == -1) {
            m_state.m_state = INVALID;
            g_dsiError.set(4);
            return true;
        }
        m_size += n;
        if (m_size - headerSize() < m_payloadSize)
            return false;
        m_state.m_state = COMPLETE;
        return false;
    } else if (state == COMPLETE) {
        int required = headerSize() + m_payloadSize - m_size + 2;
        if (bytesLeft < required) {
            trace.info(s_endGrow, bytesLeft, required);
            grow(required);
            if (g_dsiError.get() != -1)
                hbAssertFailed(310, s_file);
        }
        int n = io->transfer(m_data + m_size, required);
        if (transferFailed(n) | transferClosed(n)) {
            m_state.m_state = INVALID;
            g_dsiError.set(4);
            return true;
        }
        m_size += n;
        if (m_size - headerSize() - m_payloadSize < 2)
            return false;
        m_state.m_endMagic = getInt16(m_size - 2);
        if (m_state.m_endMagic != (short)MAGIC_END) {
            m_state.m_state = INVALID;
            g_dsiError.set(4);
            return true;
        }
        if (m_version != VERSION)
            hbAssertFailed(335, s_file);
        seek(headerSize());
        m_state.m_state = DONE;
        return true;
    }
    hbAssertFailed(345, s_file);
    return false;
}

bool CDSIStream::write(CDSIIOStream *io)
{
    CHBTrace trace(&s_write);
    if (m_state.m_state != FILLED)
        hbAssertFailed(375, s_file);
    if (m_version != VERSION)
        hbAssertFailed(377, s_file);
    m_payloadSize = pos() - headerSize();
    int end = mark();
    seek(0);
    encodeInt16(MAGIC);
    if (g_dsiError.get() != -1)
        return false;
    encodeInt16(VERSION);
    if (g_dsiError.get() != -1)
        return false;
    encodeInt16(m_clientType);
    if (g_dsiError.get() != -1)
        return false;
    encodeInt16(m_clientId);
    if (g_dsiError.get() != -1)
        return false;
    encodeInt16(m_proxyType);
    if (g_dsiError.get() != -1)
        return false;
    encodeInt16(m_stubType);
    if (g_dsiError.get() != -1)
        return false;
    encodeInt32(m_stubId);
    if (g_dsiError.get() != -1)
        return false;
    encodeInt8(m_asyncPriority);
    if (g_dsiError.get() != -1)
        return false;
    encodeInt8(m_syncPriority);
    if (g_dsiError.get() != -1)
        return false;
    encodeInt64(m_time);
    if (g_dsiError.get() != -1)
        return false;
    encodeInt16(m_checksum);
    if (g_dsiError.get() != -1)
        return false;
    encodeInt32(m_payloadSize);
    if (g_dsiError.get() != -1)
        return false;
    seek(end);
    encodeInt16((short)MAGIC_END);
    if (g_dsiError.get() != -1)
        return false;
    int n = io->transfer(m_data, m_size);
    m_state.m_state = WRITTEN;
    if (n != m_size) {
        if (trace.isEnabled(64))
            trace.debug(s_sendFailed, toString(false).c_str());
        return false;
    }
    return true;
}
