/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _Znwj=0x0807e738 _ZN17CMostRegistryLockD1Ev=0x08075598 _ZN17CObjectPushFblockC1EhjPvS0_S0_=0x09007e30 _ZN15CSpeechIOFblockC1EhjPvS0_S0_=0x089efcc4 _ZN17CMicrophoneFblockC1EhjPvS0_S0_=0x09003ba8 _ZN16CBluetoothFblockC1EhjPvS0_S0_=0x08ff1cb0 _ZN16CPhonebookFblockC1EhjPvS0_S0_=0x0900cacc _ZN16CTelephoneFblockC1EhjPvS0_S0_=0x0901e52c _ZN17CWavePlayerFblockC1EhjPvS0_S0_=0x08552adc */
#include "CMostFblockRegistry.h"

class CBluetoothFblock : public CMostFblock {
public:
    CBluetoothFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved);

private:
    char m_0[15800];
};

extern const char fileOfBluetooth[] __asm__("s_09720f48");
CMostFblock *getBluetoothFblock(unsigned instance, void *device, int reserved) __asm__("FUN_089d2654");

CMostFblock *getBluetoothFblock(unsigned instance, void *device, int reserved)
{
    if (reserved)
        hbAssertFailed(763, fileOfBluetooth);
    unsigned char id = configuredFblockId(mostConfiguration(), 84);
    unsigned address = id << 8 | instance;
    CMostFblockRegistry *registry = fblockRegistry();
    CBluetoothFblock *fblock = static_cast<CBluetoothFblock *>(registry->find(address));
    if (!fblock) {
        CMostRegistryLock lock;
        void *client = mostControlClient();
        fblock = new CBluetoothFblock(id, instance, device, client, 0);
        registry->add(address, fblock);
    } else {
        fblock->addDevice(device);
    }
    return fblock;
}

class CMicrophoneFblock : public CMostFblock {
public:
    CMicrophoneFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved);

private:
    char m_0[1368];
};

extern const char fileOfMicrophone[] __asm__("s_09723370");
CMostFblock *getMicrophoneFblock(unsigned instance, void *device, int reserved) __asm__("FUN_089d8160");

CMostFblock *getMicrophoneFblock(unsigned instance, void *device, int reserved)
{
    if (reserved)
        hbAssertFailed(763, fileOfMicrophone);
    unsigned char id = configuredFblockId(mostConfiguration(), 38);
    unsigned address = id << 8 | instance;
    CMostFblockRegistry *registry = fblockRegistry();
    CMicrophoneFblock *fblock = static_cast<CMicrophoneFblock *>(registry->find(address));
    if (!fblock) {
        CMostRegistryLock lock;
        void *client = mostControlClient();
        fblock = new CMicrophoneFblock(id, instance, device, client, 0);
        registry->add(address, fblock);
    } else {
        fblock->addDevice(device);
    }
    return fblock;
}

class CObjectPushFblock : public CMostFblock {
public:
    CObjectPushFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved);

private:
    char m_0[3536];
};

extern const char fileOfObjectPush[] __asm__("s_09723c7c");
CMostFblock *getObjectPushFblock(unsigned instance, void *device, int reserved) __asm__("FUN_089d9f58");

CMostFblock *getObjectPushFblock(unsigned instance, void *device, int reserved)
{
    if (reserved)
        hbAssertFailed(763, fileOfObjectPush);
    unsigned char id = configuredFblockId(mostConfiguration(), 244);
    unsigned address = id << 8 | instance;
    CMostFblockRegistry *registry = fblockRegistry();
    CObjectPushFblock *fblock = static_cast<CObjectPushFblock *>(registry->find(address));
    if (!fblock) {
        CMostRegistryLock lock;
        void *client = mostControlClient();
        fblock = new CObjectPushFblock(id, instance, device, client, 0);
        registry->add(address, fblock);
    } else {
        fblock->addDevice(device);
    }
    return fblock;
}

class CPhonebookFblock : public CMostFblock {
public:
    CPhonebookFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved);

private:
    char m_0[9428];
};

extern const char fileOfPhonebook[] __asm__("s_09724ac0");
CMostFblock *getPhonebookFblock(unsigned instance, void *device, int reserved) __asm__("FUN_089dce18");

CMostFblock *getPhonebookFblock(unsigned instance, void *device, int reserved)
{
    if (reserved)
        hbAssertFailed(763, fileOfPhonebook);
    unsigned char id = configuredFblockId(mostConfiguration(), 81);
    unsigned address = id << 8 | instance;
    CMostFblockRegistry *registry = fblockRegistry();
    CPhonebookFblock *fblock = static_cast<CPhonebookFblock *>(registry->find(address));
    if (!fblock) {
        CMostRegistryLock lock;
        void *client = mostControlClient();
        fblock = new CPhonebookFblock(id, instance, device, client, 0);
        registry->add(address, fblock);
    } else {
        fblock->addDevice(device);
    }
    return fblock;
}

class CSpeechIOFblock : public CMostFblock {
public:
    CSpeechIOFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved);

private:
    char m_0[5912];
};

extern const char fileOfSpeechIO[] __asm__("s_09724ff0");
CMostFblock *getSpeechIOFblock(unsigned instance, void *device, int reserved) __asm__("FUN_089de498");

CMostFblock *getSpeechIOFblock(unsigned instance, void *device, int reserved)
{
    if (reserved)
        hbAssertFailed(763, fileOfSpeechIO);
    unsigned char id = configuredFblockId(mostConfiguration(), 248);
    unsigned address = id << 8 | instance;
    CMostFblockRegistry *registry = fblockRegistry();
    CSpeechIOFblock *fblock = static_cast<CSpeechIOFblock *>(registry->find(address));
    if (!fblock) {
        CMostRegistryLock lock;
        void *client = mostControlClient();
        fblock = new CSpeechIOFblock(id, instance, device, client, 0);
        registry->add(address, fblock);
    } else {
        fblock->addDevice(device);
    }
    return fblock;
}

class CTelephoneFblock : public CMostFblock {
public:
    CTelephoneFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved);

private:
    char m_0[44236];
};

extern const char fileOfTelephone[] __asm__("s_097268c0");
CMostFblock *getTelephoneFblock(unsigned instance, void *device, int reserved) __asm__("FUN_089e9644");

CMostFblock *getTelephoneFblock(unsigned instance, void *device, int reserved)
{
    if (reserved)
        hbAssertFailed(763, fileOfTelephone);
    unsigned char id = configuredFblockId(mostConfiguration(), 80);
    unsigned address = id << 8 | instance;
    CMostFblockRegistry *registry = fblockRegistry();
    CTelephoneFblock *fblock = static_cast<CTelephoneFblock *>(registry->find(address));
    if (!fblock) {
        CMostRegistryLock lock;
        void *client = mostControlClient();
        fblock = new CTelephoneFblock(id, instance, device, client, 0);
        registry->add(address, fblock);
    } else {
        fblock->addDevice(device);
    }
    return fblock;
}

class CWavePlayerFblock : public CMostFblock {
public:
    CWavePlayerFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved);

private:
    char m_0[7460];
};

extern const char fileOfWavePlayer[] __asm__("s_095557e8");
CMostFblock *getWavePlayerFblock(unsigned instance, void *device, int reserved) __asm__("FUN_08548728");

CMostFblock *getWavePlayerFblock(unsigned instance, void *device, int reserved)
{
    if (reserved)
        hbAssertFailed(763, fileOfWavePlayer);
    unsigned char id = configuredFblockId(mostConfiguration(), 240);
    unsigned address = id << 8 | instance;
    CMostFblockRegistry *registry = fblockRegistry();
    CWavePlayerFblock *fblock = static_cast<CWavePlayerFblock *>(registry->find(address));
    if (!fblock) {
        CMostRegistryLock lock;
        void *client = mostControlClient();
        fblock = new CWavePlayerFblock(id, instance, device, client, 0);
        registry->add(address, fblock);
    } else {
        fblock->addDevice(device);
    }
    return fblock;
}
