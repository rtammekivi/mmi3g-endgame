#ifndef CASWDLLOGPRECONDITIONREADER_H
#define CASWDLLOGPRECONDITIONREADER_H

#pragma interface

#include "CASWDLLogList.h"
#include "CSWString.h"

template <class Size> class CASWDLLogModuleVersion {
public:
    CASWDLLogModuleVersion();

    CSWString m_name;
    unsigned char m_number;
    int m_result;
    Size m_validSize;
    Size m_invalidSize;
    Size m_size;
    Size m_copiedSize;
    int m_selected;
    int m_needed;
};

template <class Size> class CASWDLLogModule {
public:
    CASWDLLogModule();

    CSWString m_name;
    unsigned char m_number;
    int m_state;
    CSWString m_hardwareVersion;
    CSWString m_softwareVersion;
    int m_type;
    CSWLogList<CASWDLLogModuleVersion<Size> > m_versions;
};

template <class Size> class CASWDLLogPreConditionData {
public:
    CASWDLLogPreConditionData();
    virtual ~CASWDLLogPreConditionData();
    void read();
    int validSize() const;
    int invalidSize() const;
    int size() const;
    int copiedSize() const;

private:
    unsigned char m_version;
    int m_8;
    void *m_infoVtable;
    CSWLogList<CASWDLLogModule<Size> > m_modules;
    unsigned char m_updated;
    unsigned char m_failed;
    unsigned char m_skipped;
    int m_state;
    int m_current;
};

#endif
