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
    void read(const CSWString &directory);

private:
    void clear();
    bool readDevice(CSWFileReader &reader);
    void readEvent(CSWFileReader &reader);
    void readApplication(CSWFileReader &reader, CASWDLLogDevice<Size> &device);
    void readRetry(CSWFileReader &reader, CASWDLLogDevice<Size> &device);

    int m_4;
    int m_8;
    CSWLogList<CASWDLLogDevice<Size> > m_devices;
    char m_32[20];
    unsigned char m_updated;
    unsigned char m_failed;
    unsigned char m_skipped;
    CSWString m_date;
    CSWString m_trainName;
    int m_current;
    int m_84;
    int m_error;
    int m_92;
};

#endif
