#ifndef CASWDLLOGGENERALINFO_H
#define CASWDLLOGGENERALINFO_H

#pragma interface

#include "CSWDeviceList.h"
#include "CSWString.h"

class CSWFileReader;

class CASWDLLogGeneralInfoWriter {
public:
    CASWDLLogGeneralInfoWriter();
    virtual ~CASWDLLogGeneralInfoWriter();
    void write() __asm__("FUN_08698370");
};

class CASWDLLogGeneralInfoData {
public:
    CASWDLLogGeneralInfoData();
    virtual ~CASWDLLogGeneralInfoData();
    bool read() __asm__("FUN_08698950");

private:
    bool readUpdateError(CSWFileReader &reader) __asm__("FUN_08698718");
    bool readRelease(CSWFileReader &reader) __asm__("FUN_08698754");
    bool readSourceDevice(CSWFileReader &reader) __asm__("FUN_08698790");
    bool readUser(CSWFileReader &reader) __asm__("FUN_086987cc");
    bool readCrc(CSWFileReader &reader) __asm__("FUN_086987ee");
    bool readUserDefined(CSWFileReader &reader) __asm__("FUN_08698810");
    bool readDigest(CSWFileReader &reader) __asm__("FUN_0869884c");
    bool readSignature(CSWFileReader &reader) __asm__("FUN_08698868");
    bool readTrainName() __asm__("FUN_08698884");

    int m_4;
    CSWString m_release;
    int m_20;
    CSWString m_user;
    int m_36;
    CSWString m_trainName;
    int m_52;
    CSWKeyList m_digest;
    CSWKeyList m_signature;
};

#endif
