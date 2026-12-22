/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CNdrClientC2EPKc=0x0853f8ec _ZN10CNdrClientD2Ev=0x0853f958 _ZN11CNdrMessageC1Eji=0x08f514e8 _ZN11CNdrMessageD1Ev=0x08f51538 _ZN14CDiagnosisStubC2Ev=0x0902da20 _ZN14CDiagnosisStubD2Ev=0x0902da4c _ZN14CDtcStatusStubC2Ev=0x0853ef08 _ZN14CDtcStatusStubD2Ev=0x0853ef34 _ZN15CDtcEnvironmentC1Ei=0x08c7aa24 _ZN15CDtcEnvironmentC1Ev=0x08c7aa10 _ZN15CDtcEnvironmentD1Ev=0x08c7aa60 _ZN15CDtcServiceStubC2Ev=0x0917cc94 _ZN15CDtcServiceStubD2Ev=0x0917ccc0 _ZN15CHddTemperatureC1Ev=0x085393ac _ZN15CHddTemperatureD1Ev=0x085393f0 _ZN15CHddTemperatureaSERKS_=0x085393c0 _ZN15CNadTemperatureC1Ev=0x08736778 _ZN15CNadTemperatureD1Ev=0x087367c0 _ZN15CNadTemperatureaSERKS_=0x0873678e _ZN16CSPHDtcCollectorC1Ev=0x0888e0f4 _ZN16CSPHDtcCollectorD0Ev=0x0888d024 _ZN16CSPHDtcCollectorD1Ev=0x0888cd40 _ZN16CTelephonyClientC2EPKc=0x087307e0 _ZN16CTelephonyClientD2Ev=0x0873084c _ZN17CHddManagerClientC2EPKc=0x09032aec _ZN17CHddManagerClientD2Ev=0x09032b58 _ZN18CErrorMemoryClientC2EPKc=0x09029b84 _ZN18CErrorMemoryClientD2Ev=0x09029bf0 _ZN21CCradleDiagnoseClientC2EPKc=0x09199804 _ZN21CCradleDiagnoseClientD2Ev=0x09199870 _ZN22CAudioManagementClientC2EPKc=0x09128344 _ZN22CAudioManagementClientD2Ev=0x091283b0 _ZN7CHBListI4EDtcE6appendERKS0_=0x0806bec8 _ZN7CHBListI4EDtcEC1Ev=0x08073e7c _ZN7CHBListI4EDtcED1Ev=0x0804d504 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CPresCtrlC2Ev=0x08075388 _ZN9CPresCtrlD2Ev=0x080753b4 _ZNK7CHBListI4EDtcEixEi=0x080d3950 _ZTV16CSPHDtcCollector=0x096859c4 _ZdlPv=0x0807e414 */
#pragma interface

#include "CHBTrace.h"
#include "CDtcEnvironment.h"

extern const CHBTraceInfo traceCSPHDtcCollectorConsturctor __asm__("d_09cff988");
extern const CHBTraceInfo traceRequestStatusSIS __asm__("d_09cff970");
extern const CHBTraceInfo traceCSPHDtcCollectorResponseStatus __asm__("d_09cff964");
extern const CHBTraceInfo traceCSPHDtcCollectorOnStateUpdate __asm__("d_09cff958");
extern const CHBTraceInfo traceCSPHDtcCollectorWriteHarddiskTempDTC __asm__("d_09cff934");
extern const CHBTraceInfo traceCSPHDtcCollectorWriteTelephoneTempDTC __asm__("d_09cff94c");
extern const CHBTraceInfo traceCSPHDtcCollectorOnNADTemperatureUpdate __asm__("d_09cff940");
extern const CHBTraceInfo traceCSPHDtcCollectorOnHDDTemperatureUpdate __asm__("d_09cff928");
extern const CHBTraceInfo traceCSPHDtcCollectorOnDtcStatusUpdate __asm__("d_09cff91c");
extern const CHBTraceInfo traceCSPHDtcCollectorOnEAnntennaStateUpdate __asm__("d_09cff910");
extern const CHBTraceInfo traceRequestStatusErrorMemory __asm__("d_09cff97c");
extern const char s_09686478[];
extern const char s_09686484[];
extern const char s_09686464[];
extern const char s_09686488[];
extern const char s_09686494[];
extern const char s_096864ac[];
extern const char s_09685e1c[];
extern const char s_09685e38[];
extern const char s_09685e84[];
extern const char s_09685ec4[];
extern const char s_09685f0c[];
extern const char s_09685f28[];
extern const char s_09685f50[];
extern const char s_09685f80[];
extern const char s_09685fb8[];
extern const char s_09685fec[];
extern const char s_0968601c[];
extern const char s_09686094[];
extern const char s_0968610c[];
extern const char s_09686148[];
extern const char s_09686168[];
extern const char s_096861b0[];
extern const char s_096861d0[];
extern const char s_09686214[];
extern const char s_09686248[];
extern const char s_0968628c[];
extern const char s_096862c8[];
extern const char s_096862dc[];
extern const char s_096862e0[];
extern const char s_096862f4[];
extern const char s_0968630c[];
extern const char s_09686320[];
extern const char s_09686358[];
extern const char s_09686390[];
extern const char s_096863c8[];
extern const char s_09686404[];
extern const char s_09686440[];

extern const char *clientName __asm__("d_09a3bb90");

enum EDtc {
    DTC_CONTROL_UNIT_INTERNAL_COMMUNICATION_ERROR = 2,
    DTC_GPS_ANTENNA_ELECTRICAL_DEFECT_IN_CIRCUIT = 56,
    DTC_GPS_ANTENNA_ELECTRICAL_INTERRUPTION = 57,
    DTC_GPS_RECEIVER_NO_SIGNAL_COMMUNICATION = 58,
    DTC_TELEPHONE_ANTENNA = 73,
    DTC_AUDIO = 77,
    DTC_HARDDISK_TEMPERATURE_LOW = 83,
    DTC_TELEPHONE_TEMPERATURE_LOW = 84,
    DTC_HARDDISK_TEMPERATURE_HIGH = 87,
    DTC_TELEPHONE_TEMPERATURE_HIGH = 88
};

class CNdrValue {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int type() const;
};

class CNdrMessage {
public:
    CNdrMessage(unsigned id, int operation);
    ~CNdrMessage();
    virtual void v0();
    virtual void v1();
    virtual unsigned id() const;
    virtual void v3();
    virtual int operation() const;
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int antennaState() const;
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual const CNdrValue *value() const;

private:
    int m_4[7];
};

class CNadTemperature {
public:
    CNadTemperature();
    ~CNadTemperature();
    CNadTemperature &operator=(const CNadTemperature &other);
    signed char celsius() const { return m_celsius; }

private:
    short m_celsius;
    int m_4;
};

class CHddTemperature {
public:
    CHddTemperature();
    ~CHddTemperature();
    CHddTemperature &operator=(const CHddTemperature &other);

    int m_value;
    int m_4;
};

struct CTelephonyAttributes {
    int m_0[30];
    CNadTemperature m_nadTemperature;
    int m_128[88];
    int m_nadTemperatureValidity;
};

struct CHddManagerAttributes {
    int m_0[26];
    int m_state;
    int m_108[2];
    CHddTemperature m_temperature;
    int m_124[80];
    int m_stateValidity;
    int m_temperatureValidity;
};

struct CAudioManagementAttributes {
    int m_0[33];
    int m_dtcStatus;
    int m_136[8];
    int m_dtcStatusValidity;
};

struct CCradleDiagnoseAttributes {
    int m_0[27];
    int m_antennaState;
    int m_112[8];
    int m_antennaStateValidity;
};

class CPresCtrl {
public:
    CPresCtrl();
    virtual ~CPresCtrl();

private:
    int m_4[4];
};

class CDtcServiceStub {
public:
    CDtcServiceStub();
    virtual ~CDtcServiceStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();

private:
    int m_4[26];
};

class CDiagnosisStub {
public:
    CDiagnosisStub();
    virtual ~CDiagnosisStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();

private:
    int m_4[26];
};

class CDtcStatusStub {
public:
    CDtcStatusStub();
    virtual ~CDtcStatusStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();

private:
    int m_4[26];
};

class CServiceListener {
public:
    virtual ~CServiceListener();
    virtual void v2();
    virtual void v3();

protected:
    const void *m_attributes;

private:
    int m_8;
};

class CErrorMemoryClientService {
public:
    virtual ~CErrorMemoryClientService();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();

private:
    int m_4[3];
};

class CErrorMemoryClient : public CErrorMemoryClientService, public CServiceListener {
public:
    CErrorMemoryClient(const char *name);
    virtual ~CErrorMemoryClient();
    void registerClient(const CHBList<EDtc> &dtcs, const CHBString &name) __asm__("FUN_0856f7c8");
    void unregisterClient(const CHBString &name) __asm__("FUN_0856f7fc");
    void setError(EDtc dtc, const int &active, const CDtcEnvironment &environment) __asm__("FUN_08589080");
};

class CNdrClientService {
public:
    virtual ~CNdrClientService();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();

private:
    int m_4[3];
};

class CNdrClient : public CNdrClientService, public CServiceListener {
public:
    CNdrClient(const char *name);
    virtual ~CNdrClient();
    void registerClient(unsigned id, const CHBString &name) __asm__("FUN_0853c4dc");
    void unregisterClient(unsigned id, const CHBString &name) __asm__("FUN_0888caa4");
    int send(const CNdrMessage &message) __asm__("FUN_0853c49c");
};

class CTelephonyClientService {
public:
    virtual ~CTelephonyClientService();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();

private:
    int m_4[3];
};

class CTelephonyClient : public CTelephonyClientService, public CServiceListener {
public:
    CTelephonyClient(const char *name);
    virtual ~CTelephonyClient();
    void notify(unsigned id, int enable) __asm__("FUN_087309c8");
    int nadTemperature(CNadTemperature &temperature) const
    {
        int validity = attributes()->m_nadTemperatureValidity;
        temperature = attributes()->m_nadTemperature;
        return validity;
    }

private:
    const CTelephonyAttributes *attributes() const { return (const CTelephonyAttributes *)m_attributes; }
};

class CHddManagerClientService {
public:
    virtual ~CHddManagerClientService();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();

private:
    int m_4[3];
};

class CHddManagerClient : public CHddManagerClientService, public CServiceListener {
public:
    CHddManagerClient(const char *name);
    virtual ~CHddManagerClient();
    void notify(unsigned id, int enable) __asm__("FUN_09032d08");
    int stateValidity() const { return attributes()->m_stateValidity; }
    const int &state() const { return attributes()->m_state; }
    int temperature(CHddTemperature &temperature) const
    {
        int validity = attributes()->m_temperatureValidity;
        temperature = attributes()->m_temperature;
        return validity;
    }

private:
    const CHddManagerAttributes *attributes() const { return (const CHddManagerAttributes *)m_attributes; }
};

class CAudioManagementClientService {
public:
    virtual ~CAudioManagementClientService();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();

private:
    int m_4[3];
};

class CAudioManagementClient : public CAudioManagementClientService, public CServiceListener {
public:
    CAudioManagementClient(const char *name);
    virtual ~CAudioManagementClient();
    void notify(unsigned id, int enable) __asm__("FUN_0912852c");
    int dtcStatusValidity() const { return attributes()->m_dtcStatusValidity; }
    const int &dtcStatus() const { return attributes()->m_dtcStatus; }

private:
    const CAudioManagementAttributes *attributes() const { return (const CAudioManagementAttributes *)m_attributes; }
};

class CCradleDiagnoseClientService {
public:
    virtual ~CCradleDiagnoseClientService();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();

private:
    int m_4[3];
};

class CCradleDiagnoseClient : public CCradleDiagnoseClientService, public CServiceListener {
public:
    CCradleDiagnoseClient(const char *name);
    virtual ~CCradleDiagnoseClient();
    void notify(unsigned id, int enable) __asm__("FUN_091999ec");
    int antennaStateValidity() const { return attributes()->m_antennaStateValidity; }
    const int &antennaState() const { return attributes()->m_antennaState; }

private:
    const CCradleDiagnoseAttributes *attributes() const { return (const CCradleDiagnoseAttributes *)m_attributes; }
};

class CSPHDtcCollector : public CPresCtrl,
                         public CDtcServiceStub,
                         public CDiagnosisStub,
                         public CDtcStatusStub,
                         public CErrorMemoryClient,
                         public CNdrClient,
                         public CTelephonyClient,
                         public CHddManagerClient,
                         public CAudioManagementClient,
                         public CCradleDiagnoseClient {
public:
    CSPHDtcCollector();
    virtual ~CSPHDtcCollector();
    virtual void c2();
    virtual void requestStatus(const CHBList<EDtc> &dtcs, const int &status) __asm__("FUN_0888dc2c");
    virtual void requestStatus(const CNdrMessage &message) __asm__("FUN_0888d284");
    virtual void responseStatus(const CNdrMessage &message) __asm__("FUN_0888d35c");
    virtual void onStateUpdate(const int &state, const int &validity) __asm__("FUN_0888d5b0");
    virtual void onNADTemperatureUpdate(const short &temperature, const int &validity) __asm__("FUN_0888d900");
    virtual void onHDDTemperatureUpdate(const int &temperature, const int &validity) __asm__("FUN_0888d9ac");
    virtual void onDtcStatusUpdate(const int &status, const int &validity) __asm__("FUN_0888da84");
    virtual void onAntennaStateUpdate(const int &state, const int &validity) __asm__("FUN_0888db64");
    virtual void c11();
    virtual void c12();

private:
    void writeHarddiskTempDTC(int temperature) __asm__("FUN_0888d628");
    void writeTelephoneTempDTC(signed char temperature) __asm__("FUN_0888d78c");

    signed char m_telephoneTempState;
    signed char m_harddiskTempState;
};

CSPHDtcCollector::CSPHDtcCollector()
    : CErrorMemoryClient(s_09686478),
      CNdrClient(s_09686484),
      CTelephonyClient(s_09686464),
      CHddManagerClient(s_09686488),
      CAudioManagementClient(s_09686494),
      CCradleDiagnoseClient(s_09686464),
      m_telephoneTempState(3),
      m_harddiskTempState(3)
{
    CHBTrace trace(&traceCSPHDtcCollectorConsturctor);
    CHBList<EDtc> dtcs;
    dtcs.append(DTC_GPS_ANTENNA_ELECTRICAL_DEFECT_IN_CIRCUIT);
    dtcs.append(DTC_GPS_ANTENNA_ELECTRICAL_INTERRUPTION);
    dtcs.append(DTC_GPS_RECEIVER_NO_SIGNAL_COMMUNICATION);
    dtcs.append(DTC_CONTROL_UNIT_INTERNAL_COMMUNICATION_ERROR);
    dtcs.append(DTC_TELEPHONE_TEMPERATURE_LOW);
    dtcs.append(DTC_TELEPHONE_TEMPERATURE_HIGH);
    dtcs.append(DTC_HARDDISK_TEMPERATURE_LOW);
    dtcs.append(DTC_HARDDISK_TEMPERATURE_HIGH);
    dtcs.append(DTC_AUDIO);
    dtcs.append(DTC_TELEPHONE_ANTENNA);
    trace.info(s_096864ac);
    CErrorMemoryClient::registerClient(dtcs, clientName);
    CNdrClient::registerClient(0x200af, clientName);
    CHddManagerClient::notify(0xc0000000, 1);
    CTelephonyClient::notify(0xc000000f, 1);
    CHddManagerClient::notify(0xc0000001, 1);
    CAudioManagementClient::notify(0xc0000008, 1);
    CCradleDiagnoseClient::notify(0xc0000002, 1);
}

CSPHDtcCollector::~CSPHDtcCollector()
{
    CErrorMemoryClient::unregisterClient(clientName);
    CNdrClient::unregisterClient(0x200af, clientName);
    CHddManagerClient::notify(0xc0000000, 0);
    CTelephonyClient::notify(0xc000000f, 0);
    CHddManagerClient::notify(0xc0000001, 0);
    CAudioManagementClient::notify(0xc0000008, 0);
    CCradleDiagnoseClient::notify(0xc0000002, 0);
}

void CSPHDtcCollector::requestStatus(const CNdrMessage &message)
{
    CHBTrace trace(&traceRequestStatusSIS);
    trace.info(s_09685e1c);
    if (message.operation() != 6 && message.operation() != 0) {
        trace.error(s_09685e38);
    } else {
        unsigned id = message.id();
        if (id == 0x200af) {
            trace.info(s_09685e84);
            CNdrMessage request(id, 5);
            send(request);
        }
    }
}

void CSPHDtcCollector::responseStatus(const CNdrMessage &message)
{
    CHBTrace trace(&traceCSPHDtcCollectorResponseStatus);
    if (message.operation() != 6) {
        trace.error(s_09685ec4);
    } else if (message.id() == 0x200af) {
        if (message.value()->type() != 2) {
            trace.error(s_09685f0c);
        } else {
            switch (message.antennaState()) {
            case 1:
                trace.info(s_09685f28);
                setError(DTC_GPS_ANTENNA_ELECTRICAL_DEFECT_IN_CIRCUIT, 0, CDtcEnvironment());
                setError(DTC_GPS_ANTENNA_ELECTRICAL_INTERRUPTION, 0, CDtcEnvironment());
                setError(DTC_GPS_RECEIVER_NO_SIGNAL_COMMUNICATION, 0, CDtcEnvironment());
                break;
            case 2:
                trace.info(s_09685f50);
                setError(DTC_GPS_ANTENNA_ELECTRICAL_DEFECT_IN_CIRCUIT, 0, CDtcEnvironment());
                setError(DTC_GPS_ANTENNA_ELECTRICAL_INTERRUPTION, 1, CDtcEnvironment());
                setError(DTC_GPS_RECEIVER_NO_SIGNAL_COMMUNICATION, 0, CDtcEnvironment());
                break;
            case 3:
                trace.info(s_09685f80);
                setError(DTC_GPS_ANTENNA_ELECTRICAL_DEFECT_IN_CIRCUIT, 1, CDtcEnvironment());
                setError(DTC_GPS_ANTENNA_ELECTRICAL_INTERRUPTION, 0, CDtcEnvironment());
                setError(DTC_GPS_RECEIVER_NO_SIGNAL_COMMUNICATION, 0, CDtcEnvironment());
                break;
            case 4:
                trace.info(s_09685fb8);
                setError(DTC_GPS_ANTENNA_ELECTRICAL_DEFECT_IN_CIRCUIT, 0, CDtcEnvironment());
                setError(DTC_GPS_ANTENNA_ELECTRICAL_INTERRUPTION, 0, CDtcEnvironment());
                setError(DTC_GPS_RECEIVER_NO_SIGNAL_COMMUNICATION, 1, CDtcEnvironment());
                break;
            default:
                trace.info(s_09685fec);
                break;
            }
        }
    }
}

void CSPHDtcCollector::onStateUpdate(const int &state, const int &validity)
{
    CHBTrace trace(&traceCSPHDtcCollectorOnStateUpdate);
    if (validity == 2) {
        switch (state) {
        case 1:
        case 3:
            trace.info(s_0968601c);
            break;
        default:
            trace.info(s_09686094);
            break;
        }
    } else {
        trace.info(s_0968610c);
    }
}

void CSPHDtcCollector::writeHarddiskTempDTC(int temperature)
{
    CHBTrace trace(&traceCSPHDtcCollectorWriteHarddiskTempDTC);
    CDtcEnvironment environment(3);
    unsigned char data[3];
    data[0] = 26;
    data[1] = 100;
    data[2] = temperature + 100;
    environment.assign(data, 3, 0);
    if (temperature < -30) {
        m_harddiskTempState = 1;
        setError(DTC_HARDDISK_TEMPERATURE_LOW, 0, CDtcEnvironment());
        setError(DTC_HARDDISK_TEMPERATURE_HIGH, 1, environment);
    } else if (temperature > 85) {
        m_harddiskTempState = 2;
        setError(DTC_HARDDISK_TEMPERATURE_HIGH, 0, CDtcEnvironment());
        setError(DTC_HARDDISK_TEMPERATURE_LOW, 1, environment);
    } else {
        m_harddiskTempState = 0;
        setError(DTC_HARDDISK_TEMPERATURE_HIGH, 0, CDtcEnvironment());
        setError(DTC_HARDDISK_TEMPERATURE_LOW, 0, CDtcEnvironment());
    }
}

void CSPHDtcCollector::writeTelephoneTempDTC(signed char temperature)
{
    CHBTrace trace(&traceCSPHDtcCollectorWriteTelephoneTempDTC);
    CDtcEnvironment environment(3);
    unsigned char data[3];
    data[0] = 26;
    data[1] = 100;
    data[2] = temperature + 100;
    environment.assign(data, 3, 0);
    if (temperature < -30) {
        m_telephoneTempState = 1;
        setError(DTC_TELEPHONE_TEMPERATURE_LOW, 0, CDtcEnvironment());
        setError(DTC_TELEPHONE_TEMPERATURE_HIGH, 1, environment);
    } else if (temperature > 85) {
        m_telephoneTempState = 2;
        setError(DTC_TELEPHONE_TEMPERATURE_HIGH, 0, CDtcEnvironment());
        setError(DTC_TELEPHONE_TEMPERATURE_LOW, 1, environment);
    } else {
        m_telephoneTempState = 0;
        setError(DTC_TELEPHONE_TEMPERATURE_HIGH, 0, CDtcEnvironment());
        setError(DTC_TELEPHONE_TEMPERATURE_LOW, 0, CDtcEnvironment());
    }
}

void CSPHDtcCollector::onNADTemperatureUpdate(const short &temperature, const int &validity)
{
    CHBTrace trace(&traceCSPHDtcCollectorOnNADTemperatureUpdate);
    if (validity == 2) {
        trace.info(s_09686148, temperature);
        switch (m_telephoneTempState) {
        case 0:
            break;
        case 2:
            if (temperature > 85)
                break;
        case 1:
            if (temperature < -30)
                break;
        default:
            writeTelephoneTempDTC(temperature);
            break;
        }
    } else {
        trace.info(s_09686168);
    }
}

void CSPHDtcCollector::onHDDTemperatureUpdate(const int &temperature, const int &validity)
{
    CHBTrace trace(&traceCSPHDtcCollectorOnHDDTemperatureUpdate);
    if (validity == 2 || temperature < -273) {
        int celsius = temperature;
        celsius /= 10;
        trace.info(s_096861b0, celsius);
        switch (m_harddiskTempState) {
        case 0:
            break;
        case 2:
            if (celsius > 85)
                break;
        case 1:
            if (celsius < -30)
                break;
        default:
            writeHarddiskTempDTC(celsius);
            break;
        }
    } else {
        trace.info(s_096861d0);
    }
}

void CSPHDtcCollector::onDtcStatusUpdate(const int &status, const int &validity)
{
    CHBTrace trace(&traceCSPHDtcCollectorOnDtcStatusUpdate);
    if (validity == 2) {
        switch (status) {
        case 2:
            setError(DTC_AUDIO, 1, CDtcEnvironment());
            break;
        case 1:
            setError(DTC_AUDIO, 0, CDtcEnvironment());
            break;
        default:
            trace.info(s_09686214);
            break;
        }
    } else {
        trace.info(s_09686248);
    }
}

void CSPHDtcCollector::onAntennaStateUpdate(const int &state, const int &validity)
{
    CHBTrace trace(&traceCSPHDtcCollectorOnEAnntennaStateUpdate);
    if (validity == 2) {
        if (state == 3)
            setError(DTC_TELEPHONE_ANTENNA, 0, CDtcEnvironment());
        else
            setError(DTC_TELEPHONE_ANTENNA, 1, CDtcEnvironment());
    } else {
        trace.info(s_0968628c);
    }
}

void CSPHDtcCollector::requestStatus(const CHBList<EDtc> &dtcs, const int &status)
{
    CHBTrace trace(&traceRequestStatusErrorMemory);
    switch (status) {
    case 1:
        trace.info(s_096862c8);
        for (int i = 0; i < dtcs.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_096862dc, dtcs[i]);
            switch ((unsigned)dtcs[i]) {
            case DTC_GPS_ANTENNA_ELECTRICAL_DEFECT_IN_CIRCUIT:
            case DTC_GPS_ANTENNA_ELECTRICAL_INTERRUPTION:
            case DTC_GPS_RECEIVER_NO_SIGNAL_COMMUNICATION:
            case DTC_CONTROL_UNIT_INTERNAL_COMMUNICATION_ERROR:
            case DTC_TELEPHONE_TEMPERATURE_LOW:
            case DTC_TELEPHONE_TEMPERATURE_HIGH:
            case DTC_HARDDISK_TEMPERATURE_LOW:
            case DTC_HARDDISK_TEMPERATURE_HIGH:
            case DTC_AUDIO:
            case DTC_TELEPHONE_ANTENNA:
                break;
            default:
                if (trace.isEnabled(64))
                    trace.debug(s_096862e0, dtcs[i]);
                break;
            }
        }
        break;
    case 2:
        trace.info(s_096862f4);
        for (int i = 0; i < dtcs.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_096862dc, dtcs[i]);
        }
        break;
    case 3: {
        trace.info(s_0968630c);
        int antennaRequested = 0;
        int telephoneChecked = 0;
        int harddiskChecked = 0;
        for (int i = 0; i < dtcs.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_096862dc, dtcs[i]);
            switch ((unsigned)dtcs[i]) {
            case DTC_GPS_ANTENNA_ELECTRICAL_DEFECT_IN_CIRCUIT:
            case DTC_GPS_ANTENNA_ELECTRICAL_INTERRUPTION:
            case DTC_GPS_RECEIVER_NO_SIGNAL_COMMUNICATION:
                if (!antennaRequested) {
                    antennaRequested = 1;
                    send(CNdrMessage(0x200af, 5));
                }
                break;
            case DTC_CONTROL_UNIT_INTERNAL_COMMUNICATION_ERROR: {
                int validity = stateValidity();
                int state = CHddManagerClient::state();
                if (validity == 2) {
                    switch (state) {
                    case 1:
                    case 3:
                        trace.info(s_0968601c);
                        break;
                    default:
                        trace.info(s_09686094);
                        break;
                    }
                } else {
                    trace.info(s_09686320);
                }
                break;
            }
            case DTC_TELEPHONE_TEMPERATURE_LOW:
            case DTC_TELEPHONE_TEMPERATURE_HIGH:
                if (!telephoneChecked) {
                    CNadTemperature nad;
                    telephoneChecked = 1;
                    if (nadTemperature(nad) == 2)
                        writeTelephoneTempDTC(nad.celsius());
                    else
                        trace.info(s_09686358);
                }
                break;
            case DTC_HARDDISK_TEMPERATURE_LOW:
            case DTC_HARDDISK_TEMPERATURE_HIGH:
                if (!harddiskChecked) {
                    CHddTemperature hdd;
                    harddiskChecked = 1;
                    if (temperature(hdd) == 2 || hdd.m_value < -273)
                        writeHarddiskTempDTC(hdd.m_value / 10);
                    else
                        trace.info(s_09686390);
                }
                break;
            case DTC_AUDIO: {
                int validity = dtcStatusValidity();
                int dtcStatus = CAudioManagementClient::dtcStatus();
                if (validity == 2) {
                    switch (dtcStatus) {
                    case 2:
                        setError(DTC_AUDIO, 1, CDtcEnvironment());
                        break;
                    case 1:
                        setError(DTC_AUDIO, 0, CDtcEnvironment());
                        break;
                    default:
                        trace.info(s_096863c8);
                        break;
                    }
                } else {
                    trace.info(s_09686404);
                }
                break;
            }
            case DTC_TELEPHONE_ANTENNA: {
                int validity = antennaStateValidity();
                int state = antennaState();
                if (validity == 2) {
                    if (state == 3)
                        setError(DTC_TELEPHONE_ANTENNA, 0, CDtcEnvironment());
                    else
                        setError(DTC_TELEPHONE_ANTENNA, 1, CDtcEnvironment());
                } else {
                    trace.info(s_0968628c);
                }
            }
            default:
                if (trace.isEnabled(64))
                    trace.debug(s_096862e0, dtcs[i]);
                break;
            }
        }
        break;
    }
    default:
        trace.info(s_09686440, status);
        break;
    }
}
