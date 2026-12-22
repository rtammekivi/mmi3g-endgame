#ifndef CTUNERANNOUNCEMENTPRESCTRL_H
#define CTUNERANNOUNCEMENTPRESCTRL_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

struct CInterfaceVersion {
    int m_major;
    int m_minor;
    int m_patch;
};

class CAMFMTunerListener;
class CAMFMTunerEngineeringListener;
class CDABTunerListener;
class CDABTunerEngineeringListener;

class CAMFMTunerProxy {
public:
    static CAMFMTunerProxy *getProxy(const char *roleName) __asm__("FUN_0912bc10");
    static void releaseProxy(const char *roleName) __asm__("FUN_0912bc68");
    void addListener(unsigned id, CAMFMTunerListener *listener) __asm__("FUN_0912bcc8");
    void removeListener(CAMFMTunerListener *listener) __asm__("FUN_0912bcf0");
    const int &getDetectedDevice() const { return m_detectedDevice; }

private:
    char m_pad0[0xe4];
    int m_detectedDevice;
};

class CAMFMTunerEngineeringProxy {
public:
    static CAMFMTunerEngineeringProxy *getProxy(const char *roleName) __asm__("FUN_0912f398");
    static void releaseProxy(const char *roleName) __asm__("FUN_0912f3f0");
    void addListener(unsigned id, CAMFMTunerEngineeringListener *listener) __asm__("FUN_0912f438");
    void removeListener(CAMFMTunerEngineeringListener *listener) __asm__("FUN_0912f44c");
    void setAnnouncementSwitch(int filter) __asm__("FUN_0912f654");
    void abortAnnouncement(const int &type) __asm__("FUN_0912f61c");
    const int &getAnnouncementStatus() const { return m_announcementStatus; }
    const CHBString &getAnnouncementStationName() const { return m_announcementStationName; }
    const unsigned char &getAnnouncementSwitchStatus() const { return m_announcementSwitchStatus; }
    const int &getTP() const { return m_tp; }
    const int &getOccupied() const { return m_occupied; }

private:
    char m_pad0[0x118];
    int m_announcementStatus;
    CHBString m_announcementStationName;
    unsigned char m_announcementSwitchStatus;
    int m_tp;
    int m_occupied;
};

struct CDABService {
    int m_0[3];
    CHBString m_name;
};

class CDABTunerProxy {
public:
    static CDABTunerProxy *getProxy(const char *roleName) __asm__("FUN_0916a42c");
    static void releaseProxy(const char *roleName) __asm__("FUN_0916a484");
    void addListener(unsigned id, CDABTunerListener *listener) __asm__("FUN_0916a4e4");
    void removeListener(CDABTunerListener *listener) __asm__("FUN_0916a50c");
    const CDABService &getSelectedService() const { return m_selectedService; }
    const int &getDetectedDevice() const { return m_detectedDevice; }

private:
    char m_pad0[0x74];
    CDABService m_selectedService;
    char m_pad132[0x1dc - 0x84];
    int m_detectedDevice;
};

class CDABTunerEngineeringProxy {
public:
    static CDABTunerEngineeringProxy *getProxy(const char *roleName) __asm__("FUN_0916eba0");
    static void releaseProxy(const char *roleName) __asm__("FUN_0916ebf8");
    void addListener(unsigned id, CDABTunerEngineeringListener *listener) __asm__("FUN_0916ec40");
    void removeListener(CDABTunerEngineeringListener *listener) __asm__("FUN_0916ec54");
    void setAnnouncementFilter(unsigned short filter) __asm__("FUN_0916ef50");
    void abortAnnouncement(unsigned short mask) __asm__("FUN_0916ef18");
    const unsigned short &getAnnouncementFilter() const { return m_announcementFilter; }
    const int &getAnnouncementStatus() const { return m_announcementStatus; }
    const unsigned short &getAnnouncementSupport() const { return m_announcementSupport; }
    const int &getOccupied() const { return m_occupied; }

private:
    char m_pad0[0x13e];
    unsigned short m_announcementFilter;
    int m_announcementStatus;
    unsigned short m_announcementSupport;
    int m_occupied;
};

class CHBTimerListener;

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int ms, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isRunning() const { return m_id != 0; }

private:
    int m_0[3];
    int m_id;
};

int isTimerEvent(int id, const CHBTimer &timer) __asm__("FUN_080949b0");

struct CHBNotificationEvent {
    char m_pad0[20];
    int m_timerId;
    char m_pad24[4];
    unsigned m_id;
};

class CHBComponentBase {
public:
    CHBComponentBase();
    virtual ~CHBComponentBase();
    virtual CInterfaceVersion getInterfaceVersion() = 0;

private:
    int m_4[4];
};

class CSPHTunerAnnouncementStub {
public:
    CSPHTunerAnnouncementStub();
    virtual ~CSPHTunerAnnouncementStub();
    virtual void processEvent(const CHBNotificationEvent &event);
    virtual CInterfaceVersion getInterfaceVersion() = 0;
    virtual void updateFilter(unsigned short filter);
    virtual void updateAvailability(unsigned short mask);
    virtual void updateStatus(const int &status);
    virtual void updateStationName(const CHBString &name);
    virtual void requestSetFilter(const unsigned short &filter) = 0;
    virtual void requestAbort(const unsigned short &type) = 0;
    virtual void onClientAttached();
    virtual void onClientDetached();
    const int &getStatus() const { return m_status; }
    const CHBString &getStationName() const { return m_stationName; }

protected:
    int m_4[27];
    int m_status;
    CHBString m_stationName;
    char m_pad120[16];
};

class CAMFMTunerListener {
public:
    CAMFMTunerListener();
    virtual ~CAMFMTunerListener();
    virtual void processFMNotificationEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CAMFMTunerEngineeringListener {
public:
    CAMFMTunerEngineeringListener();
    virtual ~CAMFMTunerEngineeringListener();
    virtual void processFMEngineeringNotificationEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CDABTunerListener {
public:
    CDABTunerListener();
    virtual ~CDABTunerListener();
    virtual void processDABNotificationEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CDABTunerEngineeringListener {
public:
    CDABTunerEngineeringListener();
    virtual ~CDABTunerEngineeringListener();
    virtual void processDABEngineeringNotificationEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processTimerEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CTunerAnnouncementPresCtrl : public CHBComponentBase,
                                   public CSPHTunerAnnouncementStub,
                                   public CAMFMTunerListener,
                                   public CAMFMTunerEngineeringListener,
                                   public CDABTunerListener,
                                   public CDABTunerEngineeringListener,
                                   public CHBTimerListener {
public:
    CTunerAnnouncementPresCtrl();
    virtual ~CTunerAnnouncementPresCtrl();
    virtual CInterfaceVersion getInterfaceVersion() __asm__("FUN_089acc64");
    virtual void processFMNotificationEvent(const CHBNotificationEvent &event) __asm__("FUN_089adf6c");
    virtual void processFMEngineeringNotificationEvent(const CHBNotificationEvent &event) __asm__("FUN_089ae3fc");
    virtual void processDABNotificationEvent(const CHBNotificationEvent &event) __asm__("FUN_089ae2bc");
    virtual void processDABEngineeringNotificationEvent(const CHBNotificationEvent &event) __asm__("FUN_089ae0f4");
    virtual void processTimerEvent(const CHBNotificationEvent &event) __asm__("FUN_089ad5b8");
    virtual void requestSetFilter(const unsigned short &filter) __asm__("FUN_089adfe4");
    virtual void requestAbort(const unsigned short &type) __asm__("FUN_089acd44");

private:
    void updateAvailability() __asm__("FUN_089ace54");
    void updateStationName() __asm__("FUN_089ad774");
    void updateStatus() __asm__("FUN_089ad88c");
    void updateSource() __asm__("FUN_089ad9c4");
    void sendFilter() __asm__("FUN_089ad0a4");
    void processFMStatusDetectedDevice() __asm__("FUN_089adedc");
    void processFMEngineeringStatusTP() __asm__("FUN_089addf0");
    void processFMEngineeringStatusOccupied() __asm__("FUN_089ade6c");
    void processFMEngineeringStatusAnnouncementStatus() __asm__("FUN_089ae19c");
    void processFMEngineeringStatusAnnouncementStationName() __asm__("FUN_089ae35c");
    void processFMEngineeringStatusAnnouncementSwitchStatus() __asm__("FUN_089ad464");
    void processDABStatusDetectedDevice() __asm__("FUN_089add70");
    void processDABStatusSelectedService() __asm__("FUN_089ae220");
    void processDABStatusServiceState() __asm__("FUN_089adce0");
    void processDABEngineeringStatusOccupied() __asm__("FUN_089adc70");
    void processDABEngineeringStatusAnnouncementSupport() __asm__("FUN_089adc04");
    void processDABEngineeringStatusAnnouncementStatus() __asm__("FUN_089ae060");
    void processDABEngineeringStatusAnnouncementFilter() __asm__("FUN_089ad380");

    CAMFMTunerProxy *m_fm;
    CAMFMTunerEngineeringProxy *m_fmEngineering;
    CDABTunerProxy *m_dab;
    CDABTunerEngineeringProxy *m_dabEngineering;
    int m_fmAvailable;
    int m_dabAvailable;
    int m_fmOccupied;
    int m_dabOccupied;
    int m_dabIsTrafficSource;
    int m_dabIsAlarmSource;
    int m_fmAnnouncementStatus;
    CHBString m_fmStationName;
    unsigned char m_fmFilter;
    int m_fmTP;
    CHBString m_dabStationName;
    int m_dabServiceState;
    int m_dabAnnouncementStatus;
    unsigned short m_dabFilter;
    unsigned short m_dabSupport;
    unsigned short m_filter;
    unsigned short m_dabFilterToSend;
    unsigned char m_fmFilterToSend;
    unsigned char m_dabFilterRetries;
    unsigned char m_fmFilterRetries;
    CHBTimer m_fmFilterTimer;
    CHBTimer m_dabFilterTimer;
    int m_ircStatus;
};

CHBString &trimString(CHBString &s) __asm__("FUN_08078b58");
int setDABMask(int mask) __asm__("FUN_089acc88");
const char *fmAnnouncementName(int status) __asm__("FUN_089acf74");
const char *dabServiceStateName(int state) __asm__("FUN_089acfb4");
const char *dabAnnouncementName(int status) __asm__("FUN_089ad000");
const char *announcementStatusName(int status) __asm__("FUN_089ad6ac") __attribute__((const));

extern const char emptyText[] __asm__("s_09712ecc");
extern const char *notText __asm__("d_09a50474");
extern const char *offText __asm__("d_09a50478");
extern const char *onText __asm__("d_09a5047c");
extern const char *unknownEventText __asm__("d_09a50480");

#endif
