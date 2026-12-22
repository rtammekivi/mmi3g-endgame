/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-regmove -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CNavDateTimeC1Ev=0x08e3e8a4 _ZN12CNavDateTimeD1Ev=0x08e3e908 */
#include "CSNCNavStatusControlImpl.h"

enum { FIRST_YEAR = 1980 };

void CNavStatusControlFromICB::readDateTime(const SNavCoreMessage *message)
{
    const SDateTimeResult *result = (const SDateTimeResult *)message;
    CNavDateTime dateTime;
    const unsigned char *year = &result->m_dateTime.m_year;
    dateTime.m_validParam = result->m_dateTime.m_validParam;
    dateTime.m_year = *year + FIRST_YEAR;
    dateTime.m_8 = result->m_dateTime.m_8;
    dateTime.m_9 = result->m_dateTime.m_9;
    dateTime.m_10 = result->m_dateTime.m_10;
    dateTime.m_11 = result->m_dateTime.m_11;
    dateTime.m_12 = result->m_dateTime.m_12;
    dateTime.m_13 = result->m_dateTime.m_13;
    dateTime.m_14 = result->m_dateTime.m_14;
    dateTime.m_15 = result->m_dateTime.m_15;
    dateTime.m_16 = result->m_dateTime.m_16;
    dateTime.m_17 = result->m_dateTime.m_17;
    dateTime.m_18 = result->m_dateTime.m_18;
    dateTime.m_19 = result->m_dateTime.m_19;
    m_impl->setDateTime(dateTime);
}
