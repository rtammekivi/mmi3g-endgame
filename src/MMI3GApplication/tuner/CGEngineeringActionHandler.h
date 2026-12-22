#ifndef CGENGINEERINGACTIONHANDLER_H
#define CGENGINEERINGACTIONHANDLER_H

#pragma interface
#include "CHBTrace.h"

void hbCheckFailed(int line, const char *file, const char *msg) __asm__("FUN_0807eea8");

class CHBMessageStream {
public:
    CHBMessageStream(const CHBMessageStream &stream);
    ~CHBMessageStream();

    int m_0[6];
};

class CAntennaParameter {
public:
    CAntennaParameter(int value);
    ~CAntennaParameter();
    int read(CHBMessageStream *stream, int statusOnly) __asm__("FUN_0809daf0");

    int m_0[5];
    unsigned char m_value;
};
class CHBString;

class CFblockParameter {
public:
    int value() const __asm__("FUN_0809d03c");
    int flag() const __asm__("FUN_0809e6ec");
    int bit(int index) const __asm__("FUN_08c58078");
    const CHBString &text() const __asm__("FUN_0809baa4");

    int m_0[4];
};

class CFblockFunction {
public:
    virtual ~CFblockFunction();
    virtual void vf08();
    virtual void clear();
    int setNotification() __asm__("FUN_08c5d65c");
    int removeNotification() __asm__("FUN_08c5d4d0");
    int send() __asm__("FUN_08c6d43a");

    char m_4[420];
};

class CAntennaFunction : public CFblockFunction {
public:
    int selectAll() __asm__("FUN_084e522c");
    int setActual0(int on) __asm__("FUN_08359ef4");
    int setActual1(int on) __asm__("FUN_08359f40");
    int setActual2(int on) __asm__("FUN_08359f8c");
    int setActual3(int on) __asm__("FUN_08359fd8");
    int setActual4(int on) __asm__("FUN_0835a024");
    int setActual5(int on) __asm__("FUN_0835a070");
    int setActual6(int on) __asm__("FUN_0835a0bc");
    int setActual7(int on) __asm__("FUN_0835a108");
    int setDesired0(int on) __asm__("FUN_08359c94");
    int setDesired1(int on) __asm__("FUN_08359ce0");
    int setDesired2(int on) __asm__("FUN_08359d2c");
    int setDesired3(int on) __asm__("FUN_08359d78");
    int setDesired4(int on) __asm__("FUN_08359dc4");
    int setDesired5(int on) __asm__("FUN_08359e10");
    int setDesired6(int on) __asm__("FUN_08359e5c");
    int setDesired7(int on) __asm__("FUN_08359ea8");

    CFblockParameter m_mask;
};

class CAntennaTestFunction : public CFblockFunction {
public:
    unsigned createSession() __asm__("FUN_08c68b04");
    int setSwitch(unsigned short session, int on) __asm__("FUN_084e6558");
    int selectResult(unsigned short session) __asm__("FUN_08c67a48");
    int start(unsigned short session) __asm__("FUN_08c68130");
};

class CAntennaDiagnosticsFunction : public CFblockFunction {
public:
    const CHBMessageStream &result(int session) __asm__("FUN_084e6ba8");
};

class CDiversityFunction : public CFblockFunction {
public:
    int setOn(int on) __asm__("FUN_0835a154");
    int selectAll() __asm__("FUN_084e5430");
};

class CDiversityModeFunction : public CFblockFunction {
public:
    int setMode(int mode) __asm__("FUN_0835a2a8");
    int selectAll() __asm__("FUN_084e61fc");
};

class CSeekThresholdFunction : public CFblockFunction {
public:
    int setFmFieldStrength(int tuner, unsigned char value) __asm__("FUN_0835a604");
    int setFmMultipath(int tuner, unsigned char value) __asm__("FUN_0835a67c");
    int setFmNoise(int tuner, unsigned char value) __asm__("FUN_0835a6f8");
    int setFmOffset(int tuner, unsigned char value) __asm__("FUN_0835a774");
    int setAmFieldStrength(int tuner, unsigned char value) __asm__("FUN_0835a7f0");
    int setAmMultipath(int tuner, unsigned char value) __asm__("FUN_0835a86c");
    int setAmNoise(int tuner, unsigned char value) __asm__("FUN_0835a8e8");
    int setAmOffset(int tuner, unsigned char value) __asm__("FUN_0835a964");
    int selectFmFieldStrength(int tuner) __asm__("FUN_084eb1dc");
    int selectFmMultipath(int tuner) __asm__("FUN_084eb254");
    int selectFmNoise(int tuner) __asm__("FUN_084eb2d0");
    int selectFmOffset(int tuner) __asm__("FUN_084eb34c");
    int selectAmFieldStrength(int tuner) __asm__("FUN_084eb3c8");
    int selectAmMultipath(int tuner) __asm__("FUN_084eb444");
    int selectAmNoise(int tuner) __asm__("FUN_084eb4c0");
    int selectAmOffset(int tuner) __asm__("FUN_084eb53c");
};

class CHDModeFunction : public CFblockFunction {
public:
    int setStation(int station) __asm__("FUN_0835a250");
    int setProgram(int program) __asm__("FUN_0835a1f8");
    int setMode(int mode) __asm__("FUN_0835a1a0");
    int selectAll() __asm__("FUN_084e5ec8");

    int m_1a8;
    CFblockParameter m_mode;
};

class CHDTestFunction : public CFblockFunction {
public:
    int setMode(int mode) __asm__("FUN_0835a554");
    int selectAll() __asm__("FUN_084ea9e0");

    CFblockParameter m_mode;
};

class CSwitchFunction : public CFblockFunction {
public:
    CFblockParameter m_on;
};

class CTestDataFunction : public CFblockFunction {
public:
    CFblockParameter m_mode;
    int m_1b8[2];
    CFblockParameter m_tuner;
    int m_1d0[2];
    CFblockParameter m_text;
};

class CFblockColumn {
    int m_0[4];
};

class CTestDataListFunction : public CFblockFunction {
public:
    unsigned getId(const CFblockColumn &column, int index) const __asm__("FUN_08c6248c");
    int getByte(const CFblockColumn &column, int index) const __asm__("FUN_08c625b0");
    int getShort(const CFblockColumn &column, int index) const __asm__("FUN_08c624e0");
    const CHBString &getString(const CFblockColumn &column, int index) const __asm__("FUN_08c62308");
    int getInt(const CFblockColumn &column, int index) const __asm__("FUN_08c626d8");
    unsigned frequency(int index) const { return getId(m_frequency, index); }
    unsigned char fieldStrength(int index) const { return getByte(m_fieldStrength, index); }
    unsigned short pi(int index) const { return getShort(m_pi, index); }
    const CHBString &name(int index) const { return getString(m_name, index); }
    unsigned char quality(int index) const { return getByte(m_quality, index); }
    int offset(int index) const { return getInt(m_offset, index); }
    unsigned char state(int index) const { return getByte(m_state, index); }

    unsigned char m_count;
    int m_1ac[3];
    CFblockColumn m_frequency;
    CFblockColumn m_fieldStrength;
    CFblockColumn m_pi;
    CFblockColumn m_name;
    CFblockColumn m_quality;
    CFblockColumn m_offset;
    CFblockColumn m_state;
};

class CAMFMTunerFblock {
public:
    CTestDataFunction *testData() __asm__("FUN_084ec40c");
    CAntennaFunction *antenna() __asm__("FUN_084ec484");
    CDiversityFunction *diversity() __asm__("FUN_084ec498");
    CHDModeFunction *hdMode() __asm__("FUN_084ec4fc");
    CDiversityModeFunction *diversityMode() __asm__("FUN_084ec510");
    CAntennaTestFunction *antennaTest() __asm__("FUN_084ec524");
    CAntennaDiagnosticsFunction *antennaDiagnostics() __asm__("FUN_084ec54c");
    CSwitchFunction *announcement() __asm__("FUN_084ec560");
    CTestDataListFunction *testDataList() __asm__("FUN_084ec59c");
    CSwitchFunction *backgroundTuner() __asm__("FUN_084ec628");
    CFblockFunction *hdData() __asm__("FUN_084ec6c8");
    CHDTestFunction *hdTest() __asm__("FUN_084ec70c");
    CSeekThresholdFunction *seekThresholds() __asm__("FUN_084ec784");
};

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
