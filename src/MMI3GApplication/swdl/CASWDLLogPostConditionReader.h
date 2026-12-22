#ifndef CASWDLLOGPOSTCONDITIONREADER_H
#define CASWDLLOGPOSTCONDITIONREADER_H

#pragma interface

#include "CASWDLLogList.h"
#include "CSWString.h"

class CSWFileReader;

template <class Size> class CASWDLLogApplication {
public:
    CASWDLLogApplication();

    CSWString m_name;
    unsigned char m_number;
    int m_result;
    Size m_size;
    Size m_validSize;
    Size m_copiedSize;
    Size m_reserved0;
    Size m_reserved1;
    Size m_reserved2;
    int m_error;
    int m_needed;
    int m_selected;
    int m_installed;
    int m_flags;
    CSWString m_oldVersion;
    CSWString m_newVersion;
};

template <class Size> class CASWDLLogRetry {
public:
    CASWDLLogRetry();

    unsigned char m_number;
    unsigned char m_result;
};

template <class Size> class CASWDLLogDevice {
public:
    CASWDLLogDevice();

    CSWString m_name;
    unsigned char m_number;
    CSWString m_hardwareVersion;
    CSWString m_softwareVersion;
    CSWString m_partNumber;
    int m_state;
    CSWLogList<CASWDLLogApplication<Size> > m_applications;
    CSWLogList<CASWDLLogRetry<Size> > m_retries;
};

template <class Size> class CASWDLLogPostConditionData {
public:
    CASWDLLogPostConditionData();
    virtual ~CASWDLLogPostConditionData();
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
    virtual int load(const CSWString &directory);
    virtual void read(const CSWString &directory);
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void applicationResult(int &result, int &size, int &validSize, int &copiedSize, int &retries, int &isRead,
                                   CHBString &partNumber, CHBString &softwareVersion);
    virtual void v24();
    virtual CSWString softwareVersion(int index);
    virtual CSWString partNumber(int index);

private:
    void clear();
    bool readDevice(CSWFileReader &reader);
    void readEvent(CSWFileReader &reader);
    void readApplication(CSWFileReader &reader, CASWDLLogDevice<Size> &device);
    void readRetry(CSWFileReader &reader, CASWDLLogDevice<Size> &device);

    unsigned char m_application;
    int m_8;
    CSWLogList<CASWDLLogDevice<Size> > m_devices;
    char m_32[20];
    unsigned char m_updated;
    unsigned char m_failed;
    unsigned char m_skipped;
    CSWString m_date;
    CSWString m_trainName;
    int m_current;
    int m_isData;
    int m_error;
    int m_92;
};

#endif
