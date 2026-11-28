#ifndef CATADRVUPD_H
#define CATADRVUPD_H

class CAtaDrvUpd
{
public:
    CAtaDrvUpd();
    ~CAtaDrvUpd();

    static void initDVDSingleSlotDrive();
    static void initDVDChangerDrive();
    int attachAtaDrive(const char *deviceName, const char *updateDeviceName);
    int startAtaDriveUpdate(char *fileName) const;
    int execAtaCmd(const char *command) const;
    unsigned int requestAtaDrvLoaderState();

    static void *UpdThread(void *arg);
    static void *TrkThread(void *arg);
    static void *ReadStatesThread(void *arg);
    static bool AtaDiscEject();
    static void *AtaCmdThread(void *arg);
};

#endif
