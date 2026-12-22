#ifndef CTVHI01ADAPTER_H
#define CTVHI01ADAPTER_H

#include "CHBTrace.h"
#include "CTVHI01Types.h"

#pragma interface

class CHBMessageStream;
struct CTVProgramList;
struct CTVEpgList;
struct CTVEwsList;

struct CTVTerminalMode {
    CTVTerminalMode();

    int m_status;
    int m_screenMode;
};

struct CTVKeyPress {
    CTVKeyPress();

    int m_panel;
    unsigned char m_key;
    int m_event;
};

class CTVHI01StubBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void updateTunedProgram(const CTVStation &station);
    virtual void vf14();
    virtual void vf18();
    virtual void updateFixMode(int fixed);
    virtual void updateAutostoreActive(const int &active);
    virtual void updateProgramList(const CTVProgramList &programs);
    virtual void updateSource(unsigned char source);
    virtual void updateNormList(const CHBMessageStream &norms);
    virtual void updateNormArea(const unsigned char &area);
    virtual void updateNormAreaSubList(const CHBMessageStream &areas);
    virtual void updateAudioFormat(unsigned char format);
    virtual void updateAVNorm(const int &norm);
    virtual void updateTerminalMode(const CTVTerminalMode &mode);
    virtual void updateKeyPanelStatus(const int &status);
    virtual void updateMuteStatus(const int &status);
    virtual void updateEpgMode(int mode);
    virtual void updateEpgProgress(unsigned char progress);
    virtual void updateEpgList(const CTVEpgList &list);
    virtual void updateEpgDetails(const CTVEpgInfo &details);
    virtual void updateKeyPress(const CTVKeyPress &key);
    virtual void updatePresetKeyPanel(const int &panel);
    virtual void updateDDATurn(const CTVKeyCommand &turn);
    virtual void vf68();
    virtual void updateEwsList(const CTVEwsList &list);
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void vfb0();
    virtual void vfb4();
    virtual void vfb8();
    virtual void vfbc();
    virtual void vfc0();
    virtual void vfc4();
    virtual void responseTuneUpDown(const int &success);
    virtual void rejectTuneUpDown(const int &rejected);
    virtual void responseFixMode(const int &success);
    virtual void responseAutostore(const int &success);
    virtual void rejectAutostore(const int &rejected);
    virtual void responseTuneTo(const int &success);
    virtual void rejectTuneTo(const int &rejected);
    virtual void responseNormAreaSubList(const int &success);
    virtual void responseNormArea(const int &success);
    virtual void responseSource(const int &success);
    virtual void rejectSource(const int &rejected);
    virtual void responseAudioFormat(const int &success);
    virtual void responseAVNorm(const int &success);
    virtual void responseTerminalMode(const int &success);
    virtual void responseKeyPanelStatus(const int &success);
    virtual void responseEpgMode(const int &success);
    virtual void responseEpgDetails(const int &success);
    virtual void responseKeyPress(const int &success);
    virtual void responsePresetKeyPanel(const int &success);
    virtual void responseDDATurn(const int &success);
};

class CTVByteParameter {
public:
    int get() const __asm__("FUN_0809d03c");
    unsigned char value() const { return get(); }

    int m_0[6];
};

class CTVSignedByteParameter {
public:
    int get() const __asm__("FUN_0809d178");
    signed char value() const { return get(); }

    int m_0[6];
};

class CTVFlagParameter {
public:
    int value() const __asm__("FUN_0809e6ec");

    int m_0[5];
};

class CTVIdParameter {
public:
    unsigned value() const __asm__("FUN_0809d514");

    int m_0[6];
};

class CTVStringParameter {
public:
    const CHBString &value() const __asm__("FUN_08c57118");

    int m_0[12];
};

class CTVStreamParameter {
public:
    const CHBMessageStream &value() const __asm__("FUN_0809baa4");

    int m_0[12];
};

class CTVProperty {
public:
    int send(int opType) __asm__("FUN_08c5ae20");
    int setNotification() __asm__("FUN_08c5d65c");
    int clearNotification() __asm__("FUN_08c5d4d0");

    int m_0[106];
};

class CTVMethod {
public:
    int send(int opType) __asm__("FUN_08c65774");
    int error() const __asm__("FUN_080b40c0");
    unsigned char errorCode() const { return error(); }

    int m_0[108];
};

class CTVByteProperty : public CTVProperty {
public:
    CTVByteParameter m_value;
};

class CTVFlagProperty : public CTVProperty {
public:
    CTVFlagParameter m_value;
};

class CTVStreamProperty : public CTVProperty {
public:
    CTVStreamParameter m_value;
};

struct CTVFuncEvent {
    enum { Status = 1, Error = 4, Processing = 6, Result = 7 };

    int m_0[5];
    int m_reason;
    int m_24;
    int m_arrayPosition;
    int m_recordPosition;
};

class CTVHI01Adapter {
public:
    virtual ~CTVHI01Adapter();
    virtual int processEvent(CTVFuncEvent *event);

protected:
    CTVHI01StubBase *m_stub;
};

namespace NTVHI01Conversion {

int convertTVTypeToSType(const int &value) __asm__("FUN_08fac2e0");
int convertSTypeToTVType(const unsigned char &value) __asm__("FUN_08fac3b8");
int convertSGModeToMOMode(const int &value) __asm__("FUN_08fac464");
void convertTVNormAreaToSystem(CTVSignal &system, int area) __asm__("FUN_08fac4c0");
void convertMOVideoFormatToSGSystem(CTVSignal &system, int format) __asm__("FUN_08fac568");
int isFixMode(const int &value) __asm__("FUN_08fac5c8");
int convertMOAVNormToSGTVStandard(const unsigned char &value) __asm__("FUN_08fac668");
int convertMOTMStatusToSGTMStatus(const unsigned char &value) __asm__("FUN_08fac764");
int convertMOScreenModeTTToSGScreenModeTT(const unsigned char &value) __asm__("FUN_08fac89c");
int convertMOKeyPanelStatusToSGKeyPanelStatus(const unsigned char &value) __asm__("FUN_08fac9ac");
int convertMOTVMuteStatusToSGTVMuteStatus(const unsigned char &value) __asm__("FUN_08faca14");
int convertMOCASInfoToSGCASInfo(const unsigned char &value) __asm__("FUN_08faca90");
int convertSGKBDIDToMOKBDID(const int &value) __asm__("FUN_08facb0c");
int convertMOKBDIDToSGKBDID(const unsigned char &value) __asm__("FUN_08facbc8");
int convertSGKBDEVToMOKBDEV(const int &value) __asm__("FUN_08facc58");
int convertMOKBDEVToSGKBDEV(const unsigned char &value) __asm__("FUN_08faccc8");
int convertMOTVPresetFBlockToSGTVPresetFBlock(const unsigned char &value) __asm__("FUN_08facd9c");
int convertMOEWSTypeToSGEWSType(int value) __asm__("FUN_08face04");
int convertMOEWSAreaToSGEWSArea(int value) __asm__("FUN_08faceb4");
unsigned char convertBcdToDecimal(unsigned char value) __asm__("FUN_08facf34");

}

#endif
