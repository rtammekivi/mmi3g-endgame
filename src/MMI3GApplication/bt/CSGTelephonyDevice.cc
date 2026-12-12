/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10C_093d5154C2Ev=0x08075388 _ZN10C_093d5154D2Ev=0x080753b4 _ZN8CHBMutexC1Eii=0x08084800 _ZGVZN18CSGTelephonyDevice19reserveReaderThreadERK9CHBStringE7s_mutex=0x09cdda0c _ZZN18CSGTelephonyDevice19reserveReaderThreadERK9CHBStringE7s_mutex=0x09cdda14 __tcf_0=0x0849df8c atexit=0x0804bfac _ZN8CHBMutexD1Ev=0x08084844 _ZN8CGScpApiC1ERK9CHBStringS2_S2_i=0x08f70834 _ZN8CGScpApiD1Ev=0x08f70a00 _ZN12CSGTelDevSMSC1EP8CGScpApiRK9CHBString=0x084a0ac0 _ZN12CSGTelDevSMSD1Ev=0x084a0b88 _ZN17CSGTelDevSWUpdateC1EP8CGScpApiRK9CHBString=0x084bbab0 _ZN17CSGTelDevSWUpdateD1Ev=0x084bbb68 _ZN19CSGTelDevDeviceDataC1EP8CGScpApiRK9CHBString=0x084bcd24 _ZN19CSGTelDevDeviceDataD1Ev=0x084bcdd4 _ZN14CSGTelDevPhoneC1EP8CGScpApiRK9CHBStringS4_=0x084a6fe4 _ZN14CSGTelDevPhoneD1Ev=0x084a7144 _ZN20CSGTelDevVersionInfoC1EP8CGScpApiRK9CHBString=0x084a6398 _ZN20CSGTelDevVersionInfoD1Ev=0x084a6448 _ZN14CSGTelDevVCardC1EP8CGScpApiRK9CHBString=0x0849f7d4 _ZN14CSGTelDevVCardD1Ev=0x0849f864 _ZN15CSGTelDevDialUpC1EP8CGScpApiRK9CHBString=0x0849e300 _ZN15CSGTelDevDialUpD1Ev=0x0849e3dc _ZN18CSGTelephonyDevice19reserveReaderThreadERK9CHBString=0x0849dfa8 _ZdlPv=0x0807e414 _ZN18CSGTelephonyDeviceC1EP24CSGTelephonyDeviceConfig=0x0849e08c _ZN18CSGTelephonyDeviceD1Ev=0x0849dde4 _ZN18CSGTelephonyDeviceD0Ev=0x0849deb4 _ZTV18CSGTelephonyDevice=0x0952b800 */
#include "CSGTelephonyDevice.h"

extern const CHBTraceInfo traceTelephonyDevice __asm__("d_09cdda00");
extern const char telephonyNoReaderThread[] __asm__("s_0952b810");
extern int telephonyReaderThreads[] __asm__("d_09a37938");

int CSGTelephonyDevice::reserveReaderThread(const CHBString &name)
{
    CHBTrace trace(&traceTelephonyDevice);
    static CHBMutex s_mutex(1, 0);
    s_mutex.lock(-1);
    unsigned i;
    for (i = 1; i <= 2; i++) {
        if (telephonyReaderThreads[i] == 0) {
            telephonyReaderThreads[i] = 1;
            break;
        }
    }
    if (i > 2) {
        trace.error(telephonyNoReaderThread);
        i = 0;
    }
    s_mutex.unlock();
    return i;
}

CSGTelephonyDevice::CSGTelephonyDevice(CSGTelephonyDeviceConfig *config)
    : m_name(telephonyDeviceName()), m_readerThread(reserveReaderThread(m_name)),
      m_scp(telephonyReaderThreadName(m_readerThread), CHBString(m_name), CHBString(telephonyChannel()),
            telephonyTimeout()),
      m_sms(&m_scp, config->smsName()), m_swUpdate(&m_scp, config->serviceName()),
      m_deviceData(&m_scp, config->deviceDataName()), m_phone(&m_scp, m_name, config->serviceName()),
      m_versionInfo(&m_scp, config->serviceName()), m_vcard(&m_scp, config->vcardName()),
      m_dialUp(&m_scp, config->dialUpName())
{
}

CSGTelephonyDevice::~CSGTelephonyDevice()
{
    if (m_readerThread != 0) {
        int table = (int)telephonyReaderThreads;
        *(int *)(table + m_readerThread * 4) = 0;
    }
}
