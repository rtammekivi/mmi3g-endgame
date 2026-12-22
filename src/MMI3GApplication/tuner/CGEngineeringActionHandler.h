#ifndef CGENGINEERINGACTIONHANDLER_H
#define CGENGINEERINGACTIONHANDLER_H

#pragma interface
#include "CHBTrace.h"
#include "CAMFMTunerFblock.h"

void hbCheckFailed(int line, const char *file, const char *msg) __asm__("FUN_0807eea8");

class CEngineeringConfiguration {
public:
    int isHD() const { return m_hd; }
    int isDualTuner() const { return m_dualTuner; }

    char m_0[8];
    int m_hd;
    int m_dualTuner;
};

class CEngineeringDevice {
public:
    int findSession(const unsigned short &function) __asm__("FUN_08349b84");
    void addSession(const unsigned short &session, const unsigned short &function) __asm__("FUN_08349c00");
    void removeSession(const unsigned short &function) __asm__("FUN_08349d0c");
    const CEngineeringConfiguration &configuration() const { return m_configuration; }

    char m_0[320];
    CEngineeringConfiguration m_configuration;
};

class CTestDataInput {
public:
    virtual ~CTestDataInput();
};

class CTestDataOutput {
public:
    virtual ~CTestDataOutput();
};

CTestDataOutput &operator<<(CTestDataOutput &stream, const unsigned &value) __asm__("FUN_0805e9f6");
CTestDataOutput &operator<<(CTestDataOutput &stream, const unsigned char &value) __asm__("FUN_0805e97e");
CTestDataOutput &operator<<(CTestDataOutput &stream, const unsigned short &value) __asm__("FUN_0805e9ba");
CTestDataOutput &operator<<(CTestDataOutput &stream, const CHBString &value) __asm__("FUN_08077954");
CTestDataOutput &operator<<(CTestDataOutput &stream, const int &value) __asm__("FUN_0805edb2");

class CTestDataStream : public CTestDataInput, public CTestDataOutput {
public:
    virtual ~CTestDataStream();
    void clear() __asm__("FUN_0807a1cc");
    CTestDataStream &operator=(const CHBString &text) __asm__("FUN_0807d6b4");

    int m_8[4];
};

struct CHDTestMode {
    CHDTestMode();

    int m_value;
};

struct SSeekThresholds {
    unsigned char m_tuner;
    unsigned char m_fmFieldStrength;
    unsigned char m_fmMultipath;
    unsigned char m_fmNoise;
    unsigned char m_fmOffset;
    unsigned char m_amFieldStrength;
    unsigned char m_amMultipath;
    unsigned char m_amNoise;
    unsigned char m_amOffset;
};

struct STestData {
    int m_mode;
    unsigned char m_tuner;
    CTestDataStream m_stream;
};

class CAntennaValues {
public:
    CAntennaValues();
    ~CAntennaValues();
    void append(const signed char &value) __asm__("FUN_0832bf24");
    const signed char &last() const __asm__("FUN_0835cdb4");
    int count() const { return m_count; }

    int m_count;
    int m_4[3];
};

class CAMFMTunerEngineeringStub {
public:
    virtual ~CAMFMTunerEngineeringStub();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void responseEngineeringActive(int active);
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void responseAntenna(const unsigned char &mask);
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void responseAntennaDiagnostics(const CAntennaValues &values);
    void notifyAttribute(unsigned attribute) __asm__("FUN_08444b14");
    const int &antennaRequested() const { return m_antennaRequested; }

    char m_4[104];
    STestData m_testData;
    int m_antennaRequested;
};

class CHDTunerEngineeringStub {
public:
    virtual ~CHDTunerEngineeringStub();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void responseTestMode(const CHDTestMode &mode);
};

class CGEngineeringActionHandler {
public:
    virtual ~CGEngineeringActionHandler();
    virtual void setNotifications(const int &backgroundTuner) __asm__("FUN_0835aa94");
    virtual void clearNotifications() __asm__("FUN_0835ab28");
    virtual void resetStates() __asm__("FUN_0835ac60");
    virtual void sendAntenna(const int &operation, const unsigned char &mask) __asm__("FUN_0835afe4");
    virtual void sendDiversityMode(const int &operation, const unsigned char &mode) __asm__("FUN_0835b3d4");
    virtual void sendTestMode(const int &mode, const unsigned char &tuner) __asm__("FUN_0835b554");
    virtual void sendLinking(const unsigned char &mode) __asm__("FUN_0835b7c0");
    virtual void sendBackgroundTuner(const int &on) __asm__("FUN_0835adac");
    virtual void sendRegional(const unsigned char &mode) __asm__("FUN_0835b68c");
    virtual void sendCalibration(const int &operation, const unsigned char &tuner, const int &value)
        __asm__("FUN_0835b6e0");
    virtual void sendSharx(const unsigned char &mode) __asm__("FUN_0835b76c");
    virtual void sendRegionCode(const int &operation, const int &region) __asm__("FUN_0835c6e4");
    virtual void sendSeekThresholds(const int &operation, const SSeekThresholds &thresholds) __asm__("FUN_0835b898");
    virtual void sendTunerSelection(const int &operation, const unsigned char &tuner) __asm__("FUN_0835b814");
    virtual void requestTestDataList() __asm__("FUN_0835ba5c");
    virtual void sendAnnouncement(const int &on) __asm__("FUN_0835ba98");
    virtual void sendAntennaDiagnostics(const int &abort, const unsigned char &tuner) __asm__("FUN_0835bae8");
    virtual void setHDNotifications(const unsigned char &mask) __asm__("FUN_0835bc0c");
    virtual void sendHDTestMode(const int &operation, const int &mode) __asm__("FUN_0835bc9c");
    virtual void requestHDData(const int &reset) __asm__("FUN_0835be14");
    virtual void updateTestData(const int &list) __asm__("FUN_0835bf88");
    virtual void updateHDData(const unsigned char &mask) __asm__("FUN_0835c1ac");
    virtual void respondAntenna(const int &valid) __asm__("FUN_0835c2c0");
    virtual void respondDiversityMode(const int &valid) __asm__("FUN_0835c3e0");
    virtual void respondLinking(const int &valid) __asm__("FUN_0835c4d0");
    virtual void respondCalibration(const int &valid) __asm__("FUN_0835c558");
    virtual void respondSharx(const int &valid) __asm__("FUN_0835c5d8");
    virtual void respondRegionCode(const int &valid) __asm__("FUN_0835c7e8");
    virtual void respondRegional(const int &valid) __asm__("FUN_0835c910");
    virtual void respondSeekThresholds(const int &valid, const int &tuner) __asm__("FUN_0835ca34");
    virtual void respondTunerSelection(const int &valid) __asm__("FUN_0835c994");
    virtual void respondHDCalibration(const int &valid) __asm__("FUN_0835cb54");
    virtual void respondHDTestMode(const int &valid) __asm__("FUN_0835cbb0");
    virtual void respondHDBlending(const int &valid) __asm__("FUN_0835cca0");
    virtual void finishAntennaDiagnostics(const int &valid) __asm__("FUN_0835cdcc");

    int desiredAntennas() __asm__("FUN_0835adfc");
    int actualAntennas() __asm__("FUN_0835aef0");
    int isEngineeringActive() __asm__("FUN_0835be64");
    int testMode() __asm__("FUN_0835be74");

private:
    int m_4;
    CEngineeringDevice *m_device;
    CAMFMTunerEngineeringStub *m_stub;
    CHDTunerEngineeringStub *m_hdStub;
    CAMFMTunerFblock *m_fblock;
    int m_testTuner;
    unsigned char m_hdNotifications;
};

#endif
