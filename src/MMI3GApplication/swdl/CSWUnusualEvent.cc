/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CSWUnusualEventC1ERKS_=0x086a90c4 _ZN9CSWStringC1ERKS_=0x08609b84 _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringD1Ev=0x08609ae0 */
#include "CASWDLLoggingDataContainer.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CSWFile.h"

CASWDownloadCtrlDataContainer *swdlContainer() __asm__("FUN_08681224");

CSWUnusualEvent::CSWUnusualEvent(const CSWUnusualEvent &other)
    : m_device(other.m_device), m_version(other.m_version), m_state(other.m_state), m_code(other.m_code)
{
    if (other.m_0.empty())
        m_0 = swdlContainer()->currentTime();
    else
        m_0 = other.m_0;
}

bool CSWUnusualEvent::read(CSWFileReader &reader)
{
    return reader.read(m_0) && reader.read(m_device) && reader.read(m_version)
           && reader.read(reinterpret_cast<unsigned char &>(m_state)) && reader.read(m_code);
}

bool CSWUnusualEvent::write(CSWFileWriter &writer)
{
    return writer.write(m_0) && writer.write(m_device) && writer.write(m_version)
           && writer.write(static_cast<unsigned char>(m_state)) && writer.write(m_code);
}
