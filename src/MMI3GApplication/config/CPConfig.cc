/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CPConfigC1Ev=0x086f0250 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZTV8CPConfig=0x095d00e4 _ZN11CPInstancesC1Ev=0x08544ec0 _ZN14CPSoundDevicesC1Ev=0x086efc98 _ZN13CPSoundDeviceC1Ev=0x086efb60 _ZN13CPSoundDeviceD1Ev=0x0804d6fc _ZN10CPInstanceC1Ev=0x0854435c _ZN10CPInstanceD1Ev=0x0804d764 memcpy=0x08049910 */
#include "CHBString.h"
#include "CHBTrace.h"

#pragma interface

extern const CHBTraceInfo s_configTrace __asm__("d_09cf5b24");
extern const char s_firstCard[] __asm__("s_095d03c4");
extern const char s_secondCard[] __asm__("s_095d03dc");
extern const char s_out1[] __asm__("s_095d03f4");
extern const char s_firstThread[] __asm__("s_095d03fc");
extern const char s_sys1[] __asm__("s_095d0414");
extern const char s_secondThread[] __asm__("s_095d041c");
extern const char s_deviceAdded[] __asm__("s_095d0434");
extern const char s_configured[] __asm__("s_095d049c");
extern const char *const s_instanceNames[] __asm__("d_09a39538");

extern const char s_firstSound[] __asm__("s_095d03a4");
extern const char s_secondSound[] __asm__("s_095d03b4");

extern "C" void *memcpy(void *to, const void *from, unsigned size);

struct CSoundInfo {
    int m_0[40];
    int m_card;
    int m_device;
    int m_a8[34];
};

int openSound(void **sound, const char *name, int mode) __asm__("FUN_0804becc");
int readSoundInfo(void *sound, CSoundInfo *info) __asm__("FUN_0804c0fc");
int closeSound(void *sound) __asm__("FUN_08049168");

class CPSoundDevice {
public:
    CPSoundDevice();
    virtual ~CPSoundDevice();
    CHBString m_resource;
    CHBString m_thread;
    char m_device;
    char m_card;
    int m_channels;
    int m_sampleRate;
    int m_18[4];
};

class CPSoundDevices {
public:
    CPSoundDevices();
    void add(const CPSoundDevice &device) __asm__("FUN_086effe0");
    int m_0[13];
};

class CPNameList {
public:
    void clear() __asm__("FUN_0806e1c4");
    void release() __asm__("FUN_0807b074");
    int m_0[4];
};

class CPInstance {
public:
    CPInstance();
    virtual ~CPInstance();
    int m_4;
    int m_timeout;
    CHBString m_name;
    CPNameList m_list;
    int m_20[2];
};

class CPInstances {
public:
    CPInstances();
    CPInstance *insert(const char &id, const CPInstance &instance) __asm__("FUN_086f0214");
    int m_0[4];
};

class CPConfig {
public:
    CPConfig();
    virtual ~CPConfig();
    unsigned char m_count;
    char m_5;
    CPSoundDevices m_devices;
    CPInstances m_instances;
};

CPConfig::CPConfig() : m_count(0), m_5(1)
{
    CHBTrace trace(&s_configTrace);
    CSoundInfo info;
    int firstCard = -1;
    int firstDevice = -1;
    int secondCard = -1;
    int secondDevice = -1;
    char firstName[13];
    memcpy(firstName, s_firstSound, sizeof(firstName));
    char secondName[16];
    memcpy(secondName, s_secondSound, sizeof(secondName));
    void *sound;
    int isOpen = openSound(&sound, firstName, 1) >= 0;
    if (isOpen) {
        int isRead = readSoundInfo(sound, &info) >= 0;
        if (isRead) {
            firstCard = info.m_card;
            firstDevice = info.m_device;
        }
        closeSound(sound);
    }
    trace.info(s_firstCard, firstCard, firstDevice);
    isOpen = openSound(&sound, secondName, 1) >= 0;
    if (isOpen) {
        int isRead = readSoundInfo(sound, &info) >= 0;
        if (isRead) {
            secondCard = info.m_card;
            secondDevice = info.m_device;
        }
        closeSound(sound);
    }
    trace.info(s_secondCard, secondCard, secondDevice);
    CPSoundDevice device;
    device.m_resource = CHBString(s_out1);
    device.m_thread = CHBString(s_firstThread);
    device.m_device = firstDevice;
    device.m_card = firstCard;
    device.m_channels = 1;
    device.m_sampleRate = 22050;
    m_devices.add(device);
    device.m_resource = CHBString(s_sys1);
    device.m_thread = CHBString(s_secondThread);
    device.m_device = secondDevice;
    device.m_card = secondCard;
    device.m_channels = 1;
    device.m_sampleRate = 22050;
    if (trace.isEnabled(64))
        trace.debug(s_deviceAdded, device.m_resource.c_str(), device.m_thread.c_str(), (unsigned char)device.m_card, (unsigned char)device.m_device, device.m_sampleRate);
    m_devices.add(device);
    CPInstance instance;
    instance.m_4 = 0;
    instance.m_list.clear();
    instance.m_list.release();
    for (int i = 0; i < 14; i++) {
        instance.m_name = CHBString(s_instanceNames[i]);
        instance.m_timeout = 1000;
        m_instances.insert((char)(i + 1), instance);
    }
    trace.info(s_configured, m_count);
}
