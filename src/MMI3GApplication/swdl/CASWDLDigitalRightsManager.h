#ifndef CASWDLDIGITALRIGHTSMANAGER_H
#define CASWDLDIGITALRIGHTSMANAGER_H

#pragma interface

#include "CHBString.h"
#include "CSWFscList.h"

class CHBMessageQueue;

class CSWDiagnosisCodeList {
public:
    int count() const { return m_count; }
    const int &at(int index) const __asm__("FUN_080d3950");

private:
    int m_count;
};

class CASWDLSwEnabledEvent {
public:
    const CSWFscList &fscs() const { return m_data.fscs(); }

private:
    class Data {
    public:
        const CSWFscList &fscs() const __asm__("FUN_0869daf8");

    private:
        int m_0;
    };

    char m_0[20];
    Data m_data;
};

class CASWDLIllegalFscEvent {
public:
    const CSWIllegalFscList &fscs() const { return m_data.fscs(); }

private:
    class Data {
    public:
        const CSWIllegalFscList &fscs() const __asm__("FUN_0869d9b4");

    private:
        int m_0;
    };

    char m_0[20];
    Data m_data;
};

class CASWDLSwEnabledListener {
public:
    CASWDLSwEnabledListener();
    virtual ~CASWDLSwEnabledListener();
    virtual void onSwEnabled(const CASWDLSwEnabledEvent &event) = 0;
    void subscribe() __asm__("FUN_0869bb30");
    void unsubscribe() __asm__("FUN_0869bb68");

private:
    int m_4;
    int m_8;
    int m_12;
};

class CASWDLTimerListener {
public:
    CASWDLTimerListener();
    virtual ~CASWDLTimerListener();
    virtual void onTimer() = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CASWDLIllegalFscListener {
public:
    CASWDLIllegalFscListener();
    virtual ~CASWDLIllegalFscListener();
    virtual void onIllegalFsc(const CASWDLIllegalFscEvent &event) = 0;
    void subscribe() __asm__("FUN_0869bb4c");
    void unsubscribe() __asm__("FUN_0869bb84");

private:
    int m_4;
    int m_8;
    int m_12;
};

class CHBErrorMemoryListener {
public:
    CHBErrorMemoryListener();
    virtual ~CHBErrorMemoryListener();
    virtual void v2();
    virtual void v3();
};

class CHBDiagnosisClient {
public:
    CHBDiagnosisClient();
    virtual ~CHBDiagnosisClient();
    virtual void v2();

private:
    int m_4;
    int m_8;
    int m_12;
};

class CHBErrorData {
public:
    CHBErrorData();
    CHBErrorData(int size);
    ~CHBErrorData();
    int set(const unsigned char *data, int size, int offset) __asm__("FUN_08c7ab14");

private:
    int m_0;
};

class CHBErrorMemory {
public:
    static CHBErrorMemory *attach(const char *name, CHBErrorMemoryListener *listener) __asm__("FUN_0902a3f0");
    void detach(CHBErrorMemoryListener *listener) __asm__("FUN_0902a420");
    void report(int code, const int &status, const CHBErrorData &data) __asm__("FUN_0902a538");
};

class CSWTimer {
public:
    CSWTimer(CASWDLTimerListener *listener, const CHBString &name);
    ~CSWTimer();
    void start(int seconds, int repeat) __asm__("FUN_086ed104");
    void stop() __asm__("FUN_086ed11a");
    int isActive() __asm__("FUN_086ed130");

private:
    int m_0[4];
};

class CASWDLDigitalRightsManager : public CASWDLSwEnabledListener,
                                   public CASWDLTimerListener,
                                   public CASWDLIllegalFscListener,
                                   public CHBErrorMemoryListener,
                                   public CHBDiagnosisClient {
public:
    CASWDLDigitalRightsManager(const CHBString &user);
    virtual ~CASWDLDigitalRightsManager();
    virtual void onSwEnabled(const CASWDLSwEnabledEvent &event) __asm__("FUN_0869cfe4");
    virtual void onTimer() __asm__("FUN_0869d628");
    virtual void onIllegalFsc(const CASWDLIllegalFscEvent &event) __asm__("FUN_0869d298");
    virtual void setStatusApp(const CSWDiagnosisCodeList &codes, const int &status) __asm__("FUN_0869c7c0");
    virtual void onEnabledChanged(const CSWFscList &fscs) = 0;
    virtual void onIllegalChanged(const CSWFscList &fscs) = 0;
    virtual void onChecked(const unsigned &id, const int &error) = 0;
    virtual void v2();
    virtual void v3();
    virtual void v11();
    void checkSingle(const unsigned &id) __asm__("FUN_0869c560");

private:
    void updateSwEnabling() __asm__("FUN_0869bbdc");
    void padText(CHBString &text, unsigned width, const CHBString &fill) __asm__("FUN_0869bc38");
    void startThread(int priority) __asm__("FUN_0869c434");
    void restartThread() __asm__("FUN_0869c5d8");
    void reportStatusOfSwIds() __asm__("FUN_0869c670");
    void updateCache() __asm__("FUN_0869c8a8");
    void mergeIllegal(const CSWIllegalFscList &fscs) __asm__("FUN_0869ccd4");
    void mergeEnabled(const CSWFscList &fscs) __asm__("FUN_0869cf58");
    void reportIllegalSwIds() __asm__("FUN_0869d104");
    void reportCachedRights() __asm__("FUN_0869d538");

    CSWTimer m_timer;
    unsigned short m_thread;
    CHBString m_user;
    CSWFscList m_enabled;
    CSWIllegalFscList m_illegal;
    int m_128;
    int m_restart;
    int m_checkSingle;
    unsigned m_checkedId;
    CHBErrorMemory *m_errorMemory;
};

#endif
