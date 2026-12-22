/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN10CDSIVectorC2Eii=0x086ffdec _ZN10CDSIStreamC1Essisii=0x08700b78 _ZTV10CDSIStream=0x095d5c38 */
#include "CDSIStream.h"

extern const char s_file[] __asm__("s_095d5c48");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

CDSIStream::CDSIStream(short clientType, short clientId, int proxyType, short stubType, int stubId, int size)
    : CDSIVector(size, 2), m_magic(0), m_version(VERSION), m_clientType(clientType), m_clientId(clientId),
      m_proxyType(proxyType), m_stubType(stubType), m_stubId(stubId), m_asyncPriority(0), m_syncPriority(0),
      m_time(CDSIStreamState::now()), m_checksum(-1), m_payloadSize(0), m_state(ALLOCATED)
{
    if (m_version != VERSION)
        hbAssertFailed(93, s_file);
    int headerSize = HEADER_SIZE;
    if (headerSize >= capacity())
        hbAssertFailed(95, s_file);
    encodeUnusedByteArray(HEADER_SIZE, 0, 0x99);
    if (g_dsiError.get() != -1)
        hbAssertFailed(99, s_file);
}
