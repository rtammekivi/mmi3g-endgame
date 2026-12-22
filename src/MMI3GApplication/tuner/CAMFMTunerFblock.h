#ifndef CAMFMTUNERFBLOCK_H
#define CAMFMTUNERFBLOCK_H

#pragma interface

class CHBString;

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

class CFrequencyRequestFunction : public CFblockFunction {
public:
    int setPosition(int position) __asm__("FUN_0835dee8");
    int setCount(int count) __asm__("FUN_0835df40");
    int selectAll() __asm__("FUN_084e0f4c");
};

class CPresetFrequencyFunction : public CFblockFunction {
public:
    int setFM(int frequency) __asm__("FUN_0835e9c4");
    int setMW(int frequency) __asm__("FUN_0835ea10");
    int setLW(int frequency) __asm__("FUN_0835ea5c");
    int setSW(int frequency) __asm__("FUN_0835eaa8");
    int selectAll() __asm__("FUN_084e4c08");
};

class CPresetFrequencyHDFunction : public CFblockFunction {
public:
    int setFM(int frequency) __asm__("FUN_0835eaf4");
    int setMW(int frequency) __asm__("FUN_0835eb40");
    int setLW(int frequency) __asm__("FUN_0835eb8c");
    int setSW(int frequency) __asm__("FUN_0835ebd8");
    int setFMProgram(int program) __asm__("FUN_0835ec24");
    int setAMProgram(int program) __asm__("FUN_0835ec70");
    int selectAll() __asm__("FUN_084e4fbc");
};

class CBackgroundListFunction : public CFblockFunction {
public:
    int selectAll() __asm__("FUN_084e4794");
    int sendRequest(int opType) __asm__("FUN_08c5b6ac");
};

class CStationListFunction : public CFblockFunction {
public:
    unsigned char m_count;
};

class CStationInfoFunction : public CFblockFunction {
};

class CAvailableStationsFunction : public CFblockFunction {
};

class CAMFMTunerFblock {
public:
    CFrequencyRequestFunction *frequencyRequest() __asm__("FUN_084ec218");
    CFblockFunction *function1() __asm__("FUN_084ec22c");
    CStationInfoFunction *stationInfo() __asm__("FUN_084ec240");
    CFblockFunction *function3() __asm__("FUN_084ec254");
    CFblockFunction *function4() __asm__("FUN_084ec268");
    CFblockFunction *function5() __asm__("FUN_084ec27c");
    CFblockFunction *function6() __asm__("FUN_084ec290");
    CFblockFunction *function7() __asm__("FUN_084ec2a4");
    CFblockFunction *function8() __asm__("FUN_084ec2b8");
    CFblockFunction *function9() __asm__("FUN_084ec2cc");
    CFblockFunction *function10() __asm__("FUN_084ec2e0");
    CFblockFunction *function11() __asm__("FUN_084ec2f4");
    CFblockFunction *programType31() __asm__("FUN_084ec308");
    CFblockFunction *trafficAnnouncement() __asm__("FUN_084ec31c");
    CFblockFunction *function14() __asm__("FUN_084ec330");
    CFblockFunction *function15() __asm__("FUN_084ec344");
    CStationListFunction *autostoreListKHz() __asm__("FUN_084ec358");
    CFblockFunction *function17() __asm__("FUN_084ec36c");
    CFblockFunction *function18() __asm__("FUN_084ec380");
    CFblockFunction *function19() __asm__("FUN_084ec394");
    CFblockFunction *function20() __asm__("FUN_084ec3a8");
    CStationListFunction *autostoreList() __asm__("FUN_084ec3bc");
    CFblockFunction *function22() __asm__("FUN_084ec3d0");
    CStationListFunction *stationList() __asm__("FUN_084ec3e4");
    CFblockFunction *function24() __asm__("FUN_084ec3f8");
    CTestDataFunction *testData() __asm__("FUN_084ec40c");
    CFblockFunction *programDataHD() __asm__("FUN_084ec420");
    CBackgroundListFunction *backgroundList() __asm__("FUN_084ec434");
    CFblockFunction *function28() __asm__("FUN_084ec448");
    CPresetFrequencyFunction *presetFrequencies() __asm__("FUN_084ec45c");
    CPresetFrequencyHDFunction *presetFrequenciesHD() __asm__("FUN_084ec470");
    CAntennaFunction *antenna() __asm__("FUN_084ec484");
    CDiversityFunction *diversity() __asm__("FUN_084ec498");
    CFblockFunction *hardwareCheckHD() __asm__("FUN_084ec4ac");
    CFblockFunction *function34() __asm__("FUN_084ec4c0");
    CFblockFunction *availabilityHD() __asm__("FUN_084ec4d4");
    CFblockFunction *function36() __asm__("FUN_084ec4e8");
    CHDModeFunction *hdMode() __asm__("FUN_084ec4fc");
    CDiversityModeFunction *diversityMode() __asm__("FUN_084ec510");
    CAntennaTestFunction *antennaTest() __asm__("FUN_084ec524");
    CFblockFunction *function40() __asm__("FUN_084ec538");
    CAntennaDiagnosticsFunction *antennaDiagnostics() __asm__("FUN_084ec54c");
    CSwitchFunction *announcement() __asm__("FUN_084ec560");
    CFblockFunction *function43() __asm__("FUN_084ec574");
    CFblockFunction *function44() __asm__("FUN_084ec588");
    CTestDataListFunction *testDataList() __asm__("FUN_084ec59c");
    CStationListFunction *stationListDualTuner() __asm__("FUN_084ec5b0");
    CFblockFunction *function47() __asm__("FUN_084ec5c4");
    CFblockFunction *function48() __asm__("FUN_084ec5d8");
    CFblockFunction *function49() __asm__("FUN_084ec5ec");
    CFblockFunction *function50() __asm__("FUN_084ec600");
    CFblockFunction *function51() __asm__("FUN_084ec614");
    CSwitchFunction *backgroundTuner() __asm__("FUN_084ec628");
    CFblockFunction *function53() __asm__("FUN_084ec63c");
    CFblockFunction *function54() __asm__("FUN_084ec650");
    CFblockFunction *function55() __asm__("FUN_084ec664");
    CFblockFunction *function56() __asm__("FUN_084ec678");
    CFblockFunction *function57() __asm__("FUN_084ec68c");
    CFblockFunction *function58() __asm__("FUN_084ec6a0");
    CFblockFunction *activeStationHD() __asm__("FUN_084ec6b4");
    CFblockFunction *hdData() __asm__("FUN_084ec6c8");
    CFblockFunction *bitErrorRateHD() __asm__("FUN_084ec6dc");
    CFblockFunction *performanceHD() __asm__("FUN_084ec6f4");
    CHDTestFunction *hdTest() __asm__("FUN_084ec70c");
    CFblockFunction *calibrationHD() __asm__("FUN_084ec724");
    CFblockFunction *measurementsResetHD() __asm__("FUN_084ec73c");
    CFblockFunction *softwareVersionHD() __asm__("FUN_084ec754");
    CFblockFunction *function67() __asm__("FUN_084ec76c");
    CSeekThresholdFunction *seekThresholds() __asm__("FUN_084ec784");
    CAvailableStationsFunction *availableStations() __asm__("FUN_084ec79c");
    CFblockFunction *function70() __asm__("FUN_084ec7b4");
    CFblockFunction *function71() __asm__("FUN_084ec7cc");
    CFblockFunction *errorRateSwitchHD() __asm__("FUN_084ec7e4");
    CFblockFunction *function73() __asm__("FUN_084ec7fc");
    CFblockFunction *blendingHD() __asm__("FUN_084ec814");

    char m_0[64];
    unsigned char m_instance;
};

#endif
