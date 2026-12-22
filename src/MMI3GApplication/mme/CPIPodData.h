#ifndef CPIPODDATA_H
#define CPIPODDATA_H

#pragma interface

class CLastMode;
class CPMediaSourceKey;

struct SIPodLastMode {
    long long deviceID;
    long long mediumID;
    int m_16[8];
    int contentFilter;
    int m_52[14];
};

class CIPodPlaybackModes {
public:
    void reset() __asm__("FUN_0878b08c");

private:
    int m_0;
};

class CPIPodData {
public:
    int getStatus() const { return m_status; }
    const char *getStatusName() const { return statusName(m_status); }
    const long long &getDeviceID() const { return m_lastMode.deviceID; }
    const long long &getMediumID() const { return m_lastMode.mediumID; }
    const SIPodLastMode &getLastMode() const { return m_lastMode; }
    int isEnabled() const { return m_ready && m_active; }
    int isActive() const { return m_active; }
    long long mediumID() const { return m_lastMode.mediumID; }
    CIPodPlaybackModes &playbackModes() { return m_playbackModes; }
    void setLastMode(const CLastMode &lastMode) __asm__("FUN_0878b3ac");
    CPMediaSourceKey sourceKey() const __asm__("FUN_0878a44c");
    static const char *statusName(unsigned status) __asm__("FUN_0878f27c");
    void setStatus(int status) __asm__("FUN_0878f2c8");
    void setActive(int active) __asm__("FUN_0878f34c");

    int m_0;
    int m_status;
    SIPodLastMode m_lastMode;
    CIPodPlaybackModes m_playbackModes;
    int m_120[6];
    int m_ready;
    int m_active;
};

#endif
