/* asmtree-syms: _ZN6UbxMsgD2Ev=0x0807d040 _ZN6UbxMsgD1Ev=0x0807d058 _ZN6UbxMsgD0Ev=0x0807d070 _ZTV6UbxMsg=0x080959a4 _ZTV12UbxNavPOSLLH=0x08095b78 _ZN12UbxNavPOSLLHC1EPKhi=0x0807d098 _ZN12UbxNavPOSLLHD1Ev=0x0807f7f4 _ZN12UbxNavPOSLLHD0Ev=0x0808048c _ZN12UbxNavPOSLLH7getNameEv=0x08080400 _ZN12UbxNavPOSLLH8getClassEv=0x08080320 _ZN12UbxNavPOSLLH5getIdEv=0x08080330 _ZTV9UbxNavDOP=0x08095b98 _ZN9UbxNavDOPC1EPKhi=0x0807d1fc _ZN9UbxNavDOPD1Ev=0x0807f8d0 _ZN9UbxNavDOPD0Ev=0x080804ac _ZN9UbxNavDOP7getNameEv=0x08080414 _ZN9UbxNavDOP8getClassEv=0x08080340 _ZN9UbxNavDOP5getIdEv=0x08080350 _ZTV9UbxNavSOL=0x08095bb8 _ZN9UbxNavSOLC1EPKhi=0x0807d2b4 _ZN9UbxNavSOLD1Ev=0x0807f97c _ZN9UbxNavSOLD0Ev=0x080804cc _ZN9UbxNavSOL7getNameEv=0x08080428 _ZN9UbxNavSOL8getClassEv=0x08080360 _ZN9UbxNavSOL5getIdEv=0x08080370 _ZTV13UbxNavTIMEUTC=0x08095bd8 _ZN13UbxNavTIMEUTCC1EPKhi=0x0807d34c _ZN13UbxNavTIMEUTCD1Ev=0x0807fa18 _ZN13UbxNavTIMEUTCD0Ev=0x080804ec _ZN13UbxNavTIMEUTC7getNameEv=0x0808043c _ZN13UbxNavTIMEUTC8getClassEv=0x08080380 _ZN13UbxNavTIMEUTC5getIdEv=0x08080390 _ZTV12UbxNavVELNED=0x08095bf8 _ZN12UbxNavVELNEDC1EPKhi=0x0807d368 _ZN12UbxNavVELNEDD1Ev=0x0807fc50 _ZN12UbxNavVELNEDD0Ev=0x0808050c _ZN12UbxNavVELNED7getNameEv=0x08080450 _ZN12UbxNavVELNED8getClassEv=0x080803a0 _ZN12UbxNavVELNED5getIdEv=0x080803b0 _ZTV12UbxNavSVINFO=0x08095c18 _ZN12UbxNavSVINFOC1EPKhi=0x0807d49c _ZN12UbxNavSVINFOD1Ev=0x0807fd54 _ZN12UbxNavSVINFOD0Ev=0x0808052c _ZN12UbxNavSVINFO7getNameEv=0x08080464 _ZN12UbxNavSVINFO8getClassEv=0x080803c0 _ZN12UbxNavSVINFO5getIdEv=0x080803d0 _ZTV8UbxMonHW=0x08095c38 _ZN8UbxMonHWC1EPKhi=0x0807d4fc _ZN8UbxMonHWD1Ev=0x0807f6e0 _ZN8UbxMonHWD0Ev=0x0808054c _ZN8UbxMonHW7getNameEv=0x08080478 _ZN8UbxMonHW8getClassEv=0x080803e0 _ZN8UbxMonHW5getIdEv=0x080803f0 */
#include "UbxMessage.h"
#include "navutil.h"

UbxMsg::~UbxMsg()
{
}

int UbxMsg::check()
{
    return 0;
}

UbxNavPOSLLH::UbxNavPOSLLH(const unsigned char *data, int len)
    : UbxMsg(data, len)
{
}

int UbxNavPOSLLH::lon()
{
    return getLong(m_data + 4) / 10;
}

int UbxNavPOSLLH::lat()
{
    return getLong(m_data + 8) / 10;
}

int UbxNavPOSLLH::height()
{
    return getLong(m_data + 12) / 100;
}

int UbxNavPOSLLH::hMSL()
{
    return getLong(m_data + 16) / 100;
}

unsigned UbxNavPOSLLH::hAcc()
{
    return (unsigned long)getLong(m_data + 20) / 1000;
}

unsigned UbxNavPOSLLH::vAcc()
{
    return (unsigned long)getLong(m_data + 24) / 1000;
}

UbxNavDOP::UbxNavDOP(const unsigned char *data, int len)
    : UbxMsg(data, len)
{
}

short UbxNavDOP::pDOP()
{
    return getU16(m_data + 6) / 10;
}

short UbxNavDOP::vDOP()
{
    return getU16(m_data + 10) / 10;
}

short UbxNavDOP::hDOP()
{
    return getU16(m_data + 12) / 10;
}

UbxNavSOL::UbxNavSOL(const unsigned char *data, int len)
    : UbxMsg(data, len)
{
}

short UbxNavSOL::pDOP()
{
    return getU16(m_data + 44) / 10;
}

int UbxNavSOL::fixType()
{
    if (m_data[11] & 1) {
        switch (m_data[10]) {
        case 1:
        case 2:
            return 2;
        case 3:
        case 4:
            return 3;
        default:
            return 0;
        }
    }
    return 0;
}

UbxNavTIMEUTC::UbxNavTIMEUTC(const unsigned char *data, int len)
    : UbxMsg(data, len)
{
}

UbxNavVELNED::UbxNavVELNED(const unsigned char *data, int len)
    : UbxMsg(data, len)
{
}

unsigned UbxNavVELNED::speed()
{
    return (unsigned long)getLong(m_data + 20) * 36 / 10;
}

unsigned UbxNavVELNED::gSpeed()
{
    return (unsigned long)getLong(m_data + 28) * 36 / 10;
}

short UbxNavVELNED::heading()
{
    int h = getLong(m_data + 24) / 10000;
    if (h < 0)
        h += 3600;
    return h;
}

short UbxNavVELNED::cAcc()
{
    int h = getLong(m_data + 32) / 10000;
    if (h < 0)
        h += 3600;
    return h;
}

UbxNavSVINFO::UbxNavSVINFO(const unsigned char *data, int len)
    : UbxMsg(data, len)
{
}

int UbxNavSVINFO::azim(int i)
{
    return getLong(m_data + i * 12 + 16) / 100;
}

UbxMonHW::UbxMonHW(const unsigned char *data, int len)
    : UbxMsg(data, len)
{
}

extern void *gpsHookA __asm__("d_0809a8b8");
extern void (*gpsCallback)() __asm__("d_0809a8b4");

void setGpsHookA(void *p) __asm__("FUN_0807d518");
void setGpsHookA(void *p)
{
    gpsHookA = p;
}

void setGpsCallback(void (*f)()) __asm__("FUN_0807d530");
void setGpsCallback(void (*f)())
{
    gpsCallback = f;
}

void callGpsCallback() __asm__("FUN_0807d548");
void callGpsCallback()
{
    if (gpsCallback)
        gpsCallback();
}
