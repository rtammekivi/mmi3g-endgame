/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */

#include "CBthsBase.h"

extern const char networkCode[] __asm__("s_09952ec8");
extern const char networkName[] __asm__("s_09952ed0");
extern const char networkShortName[] __asm__("s_09952ed8");
extern const char emergencyNumber[] __asm__("s_09952f40");

int CBthsBase::requestDeviceState(int client)
{
    if (m_enabled && m_api)
        m_api->request33(0, 0, 2, client);
    return 1;
}

int CBthsBase::requestPairingState(int client)
{
    if (m_enabled && m_api)
        m_api->request36(0, 0, 2, client);
    return 1;
}

int CBthsBase::requestNetworkName(int client)
{
    if (m_enabled && m_api)
        m_api->request44(networkCode, networkName, networkShortName, 0, 2, client);
    return 1;
}

int CBthsBase::requestCallState(int client)
{
    if (m_enabled && m_api)
        m_api->request42(0, 0, 0, 2, client);
    return 1;
}

int CBthsBase::requestMessageState(int id, int client)
{
    if (m_enabled && m_api)
        m_api->request103(0, 2, 2, client);
    return 1;
}

int CBthsBase::requestDial(int client)
{
    if (m_enabled && m_api)
        m_api->request86(emergencyNumber, 129, 2, client);
    return 1;
}

int CBthsBase::requestPhonebookState(int client)
{
    if (m_enabled && m_api)
        m_api->request90(0, 0, 0, 2, client);
    return 1;
}

int CBthsBase::requestAudioState(int a, int b, int c, int d, int e, int f, int client)
{
    if (m_enabled && m_api)
        m_api->request97(0, 0, 2, client);
    return 1;
}

int CBthsBase::requestServiceCode(int id, int type, int client)
{
    if (m_enabled && m_api)
        m_api->request107(id, 42, 1, 2, client);
    return 1;
}

int CBthsBase::requestServiceState(int id, int client)
{
    if (m_enabled && m_api)
        m_api->request109(id, 42, 1, 0, 0, 2, client);
    return 1;
}

int CBthsBase::requestMessageList(int id, int type, int count, int client)
{
    if (m_enabled && m_api)
        m_api->request113(id, 4711, 0, 0, 2, client);
    return 1;
}
