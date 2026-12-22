#ifndef CSNCNAVPOSITIONINGIMPL_H
#define CSNCNAVPOSITIONINGIMPL_H

#include "CHBMessageAddress.h"
#include "CHBTimer.h"
#include "CHBTrace.h"
#include "CNavCoreRingSpeicher.h"
#include "CNavDataBuffer.h"

#pragma interface

enum { NO_THREAD = 32767 };

enum { MAX_VICINITY_MESSAGE = 2048 };

struct SPosFrequencyPayload {
    int m_address;
    int m_sequence;
    int m_frequency;
};

struct SPosFrequencyRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    SPosFrequencyPayload m_payload;
};

struct SPosDescriptionRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_raw[402];
};

struct SPosVicinityRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_address;
    int m_sequence;
    int m_size;
    char m_data[MAX_VICINITY_MESSAGE - 20];
};

struct SPosVicinityResult : public SNavCoreMessage {
    int m_error;
    int m_address;
    int m_sequence;
    int m_size;
    char m_data[1];
};

struct SPosErrorResult : public SNavCoreMessage {
    int m_address;
    int m_error;
    char m_text[1];
};

struct SPosSensorStatusResult : public SNavCoreMessage {
    int m_error;
    int m_status;
};

struct SPosPositionResult : public SNavCoreMessage {
    int m_error;
    int m_heading;
    int m_latitude;
    int m_longitude;
    int m_quality;
    int m_altitude;
};

struct SPosRawdata {
    int m_values[11];
};

struct SPosRawdataResult : public SNavCoreMessage {
    int m_error;
    SPosRawdata m_raw;
};

struct SPosGpsRaw {
    int m_values[16];
};

struct SPosGpsAccuracy {
    int m_values[5];
};

struct SPosGpsResult : public SNavCoreMessage {
    int m_error;
    SPosGpsRaw m_raw;
    SPosGpsAccuracy m_accuracy;
};

struct SPosAttribute {
    int m_kind;
    int m_value;
};

struct SPosAttributes {
    int m_values[6];
    int m_count;
    SPosAttribute m_attributes[1];
};

struct SPosAttributesResult : public SNavCoreMessage {
    int m_error;
    SPosAttributes m_attributes;
};

struct SNavGpsPosition {
    SNavGpsPosition();
    ~SNavGpsPosition();

    int m_0[2];
    int m_latitude;
    int m_longitude;
    int m_16;
    int m_satellites;
    unsigned char m_24;
    unsigned char m_25;
    unsigned short m_altitude;
    unsigned char m_quality;
    char m_29;
    int m_32;
    unsigned short m_year;
    unsigned char m_month;
    unsigned char m_day;
    int m_40;
    unsigned char m_hour;
    unsigned char m_minute;
    unsigned char m_second;
};

struct SNavGpsAccuracy {
    SNavGpsAccuracy();
    ~SNavGpsAccuracy();

    unsigned char m_first;
    unsigned char m_second;
    unsigned char m_third;
    unsigned short m_value;
};

struct SNavLocRawdata {
    SNavLocRawdata();
    ~SNavLocRawdata();

    int m_isValid;
    int m_4;
    int m_8;
    short m_speed;
    unsigned char m_14;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
};

struct SNavVehiclePosition {
    SNavVehiclePosition();
    ~SNavVehiclePosition();

    unsigned short m_heading;
    int m_latitude;
    int m_longitude;
    unsigned char m_quality;
    short m_altitude;
};

struct SNavPositionAttributes {
    SNavPositionAttributes();
    ~SNavPositionAttributes();

    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
    unsigned char m_3;
    unsigned char m_4;
    unsigned char m_5;
    CNavDataBuffer m_data;
};

struct SNavCarDisplayPosition {
    SNavCarDisplayPosition();
    ~SNavCarDisplayPosition();

    int m_0[14];
};

class CNavPositionDescription {
public:
    CNavPositionDescription();
    ~CNavPositionDescription();

private:
    int m_0[14];
};

class CNavPosObject {
public:
    CNavPosObject();
    virtual ~CNavPosObject();

private:
    int m_4[4];
};

class CSNCNavPositioningStub {
public:
    CSNCNavPositioningStub();
    virtual ~CSNCNavPositioningStub();
    virtual void v2();
    virtual void v3();
    virtual void setGpsPosition(const SNavGpsPosition &position) __asm__("FUN_08e54924");
    virtual void setSatelliteInfo(const CNavDataBuffer &data) __asm__("FUN_08e548c4");
    virtual void setGpsAccuracy(const SNavGpsAccuracy &accuracy) __asm__("FUN_08e54864");
    virtual void setSensorStatus(unsigned char status) __asm__("FUN_08e54828");
    virtual void setLocRawdata(const SNavLocRawdata &rawdata) __asm__("FUN_08e547c8");
    virtual void setLogmeter(int logmeter) __asm__("FUN_08e5478c");
    virtual void setPositionAttributes(const SNavPositionAttributes &attributes) __asm__("FUN_08e5475c");
    virtual void setCarPosDisplayFrequency(int frequency) __asm__("FUN_08e54720");
    virtual void setCarPosDisplay(const SNavCarDisplayPosition &position) __asm__("FUN_08e546f0");
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void setPosition(const SNavVehiclePosition &position) __asm__("FUN_08e5432c");
    virtual void positionDescriptionResult(const CHBMessageAddress &client, const CNavPositionDescription &description);
    virtual void sendError(const CHBMessageAddress &client, const unsigned &request, const int &code, const int &detail);
    virtual void vicinityDescriptionResult(const CHBMessageAddress &client, const CNavDataBuffer &data);
    virtual void v21();
    virtual void v22();

    void reportError(const CHBMessageAddress &client, unsigned request, int code, int detail)
    {
        sendError(client, request, code, detail);
    }

private:
    int m_4[95];
};

class CNavPosEventReceiver {
public:
    CNavPosEventReceiver();
    virtual ~CNavPosEventReceiver();
    virtual void processEvent();

private:
    int m_4[3];
};

class CNavPosTimerListener {
public:
    CNavPosTimerListener();
    virtual ~CNavPosTimerListener();
    virtual void onTimer(const CNavTimerEvent &event);

private:
    int m_4[3];
};

class CNavPosTimer : public CHBTimer {
public:
    CNavPosTimer(CNavPosTimerListener *listener);
    ~CNavPosTimer();
};

class CNavPosRingReader {
public:
    CNavPosRingReader();
    virtual ~CNavPosRingReader();
    virtual void readRingSpeicher();
};

class CSNCNavPositioningImpl;

class CNavPositioningFromGRM : public CNavPosRingReader {
public:
    CNavPositioningFromGRM(CSNCNavPositioningImpl *impl);
    virtual ~CNavPositioningFromGRM();
    virtual void readRingSpeicher();

private:
    void readRing() __asm__("FUN_081e8794");
    void readVicinityDescription(const SNavCoreMessage *message, const CHBMessageAddress &order) __asm__("FUN_081e867c");
    void readError(const SNavCoreMessage *message, const CHBMessageAddress &order) __asm__("FUN_081e85d0");

    CSNCNavPositioningImpl *m_impl;
};

class CSNCNavPositioningImpl : public CNavPosObject,
                               public CSNCNavPositioningStub,
                               public CNavPosEventReceiver,
                               public CNavPosTimerListener,
                               public CNavPosRingReader {
public:
    CSNCNavPositioningImpl();
    virtual ~CSNCNavPositioningImpl();
    virtual void requestCarPosDisplay() __asm__("FUN_081e6be8");
    virtual void requestPositionDescription(const CHBMessageAddress &client) __asm__("FUN_081e7fac");
    virtual void requestVicinityDescription(const CHBMessageAddress &client, const CNavDataBuffer &data) __asm__("FUN_081e7e54");
    virtual void requestCarPosDisplayFrequency(const CHBMessageAddress &client, const int &frequency) __asm__("FUN_081e6c10");
    virtual void readRingSpeicher() __asm__("FUN_081e77c8");
    virtual void processEvent() __asm__("FUN_081e77ec");
    virtual void onTimer(const CNavTimerEvent &event) __asm__("FUN_081e7830");
    int takeOrder(CHBMessageAddress &client, int auftragsnummer) { return m_auftragVector.take(client, auftragsnummer); }

private:
    void setNotification(int isStopped) __asm__("FUN_081e7908");
    static void registerNotification() __asm__("FUN_081e7800");
    void limit(int *value, int minimum, int maximum) __asm__("FUN_081e6d90");
    void checkRingSpeicher() __asm__("FUN_081e74fc");
    void readRing() __asm__("FUN_081e734c");
    void readMMIRingSpeicher() __asm__("FUN_081e7650");
    void readGpsRawdata(const SNavCoreMessage *message) __asm__("FUN_081e6f44");
    void readSensorStatus(const SNavCoreMessage *message) __asm__("FUN_081e6ccc");
    void readLocRawdata(const SNavCoreMessage *message) __asm__("FUN_081e6e4c");
    void readPosition(const SNavCoreMessage *message) __asm__("FUN_081e6db0");
    void readLogmeter(const SNavCoreMessage *message) __asm__("FUN_081e6d60");
    void readPositionAttributes(const SNavCoreMessage *message) __asm__("FUN_081e7200");
    void readCarPosDisplay(const SNavCoreMessage *message) __asm__("FUN_081e72c0");
    void readCarPosDisplayFrequency(const SNavCoreMessage *message) __asm__("FUN_081e6d78");
    void readPositionDescription(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e760c");

    int m_gpsCount;
    int m_sensorStatusCount;
    int m_sensorStatus;
    int m_hasPosition;
    CNavPosTimer m_timer;
    CNavOrderVector m_auftragVector;
    int m_channelGRM;
    int m_channelMMI;
    CNavPositioningFromGRM m_fromGRM;
};

extern CNavCoreRingSpeicher posRingSpeicher __asm__("d_09a76560");
extern CNavCoreRingSpeicher posRingSpeicherMMI __asm__("d_09a76570");
extern CNavCoreRingSpeicher posRingSpeicherGRM __asm__("d_09a76580");
extern unsigned short posThreadId __asm__("d_09a3297e");
extern int posLocRawdataCount __asm__("d_09a32980");

void registerPosReceiver(CNavPosEventReceiver *receiver) __asm__("FUN_081e6ba4");
void unregisterPosReceiver(CNavPosEventReceiver *receiver) __asm__("FUN_081e6bc0");
int hbThreadId() __asm__("FUN_08083014");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *copyNavData(void *target, const void *source, int size) __asm__("FUN_08defb3c");

#endif
