/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-regmove */
#pragma interface
#include "CTmcRdsDriver.h"
#include "tmcLogic.h"
#include "tmcTrace.h"

extern const char textPreferred[] __asm__("s_094313a4");

int navTraceEnabled(CTmcTraceLevel *level) __asm__("FUN_08e8319c");
int tmcPreferredServices(int country, int table, int kind, unsigned char *services, unsigned *count) __asm__("FUN_08277954");

int STmcServiceFilter::isFor(const STmcRdsStation *station) const
{
    if (m_country != 255 && m_country != tmcCodeCountry(station->m_code))
        return 0;
    if (m_table != 255 && m_table != station->m_table)
        return 0;
    if (m_service != 255 && m_service != station->m_service)
        return 0;
    return 1;
}

int STmcServiceFilter::match(STmcServiceKey *service, STmcServiceKey *key, const STmcRdsStation *station) const
{
    if (m_country != 255 && m_country != tmcCodeCountry(station->m_code))
        return -3;
    if (m_keyCountry != 255 && m_keyCountry != station->m_key.m_country)
        return -7;
    if (m_table != 255 && m_table != station->m_table)
        return -4;
    if (m_keyTable != 255 && m_keyTable != station->m_key.m_table)
        return -8;
    if (m_service != 255 && m_service != station->m_service)
        return -5;
    if (m_keyService != 255 && m_keyService != station->m_key.m_service)
        return -9;
    service->m_country = tmcCodeCountry(station->m_code);
    service->m_table = station->m_table;
    service->m_service = station->m_service;
    key->m_country = station->m_key.m_country;
    key->m_table = station->m_key.m_table;
    key->m_service = station->m_key.m_service;
    return 1;
}

int STmcServiceFilter::isPreferred(const STmcServiceKey *key) const
{
    unsigned i;
    bool isFound = true;
    if (isEither(m_kind == 0, m_kind == 2) && m_10 >= 0) {
        unsigned char services[16];
        unsigned count = sizeof(services);
        if (!tmcPreferredServices(key->m_country, key->m_table, m_10, services, &count) && count) {
            if (navTraceEnabled(&tmcInfo)) {
                for (i = 0; i < count; i++)
                    navTrace(&tmcInfo, textPreferred, services[i]);
            }
            isFound = false;
            for (i = 0; isBoth(!isFound, i < count); i++) {
                if (key->m_service == services[i])
                    isFound = true;
            }
        }
    }
    return isFound;
}
