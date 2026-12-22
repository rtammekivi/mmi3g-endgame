#ifndef CSPHSWDLDEVICEINFOSTUBDEBUG_H
#define CSPHSWDLDEVICEINFOSTUBDEBUG_H

#pragma interface

#include "CASWDownloadCtrlDataContainer.h"
#include "CHBList.h"
#include "CHBTrace.h"
#include "CSwdlString.h"

template <> const unsigned char &CHBList<unsigned char>::operator[](int i) const;
template <> const int &CHBList<int>::operator[](int i) const;
template <> const unsigned &CHBList<unsigned>::operator[](int i) const;
template <> const CHBString &CHBList<CHBString>::operator[](int i) const;

template <class T> inline const T &item(const CHBList<T> &list, int i)
{
    return list[i];
}

class CSPHSwdlDeviceInfoStub {
public:
    virtual ~CSPHSwdlDeviceInfoStub();
    void setSummaryChanged(const CHBString &summary) __asm__("FUN_08720864");
    void responseGetFileDetails(const int &result, const unsigned &installed, const unsigned &available,
                                const unsigned &target, const int &updated, const int &languageError,
                                const CHBString &file, const CHBString &path) __asm__("FUN_08720044");
    void responseGetFileNames(const CHBList<CHBString> &names) __asm__("FUN_08720144");
    void responseGetAdditionalInfo(const CHBList<int> &info) __asm__("FUN_087201e4");
    void responseGetTargetVersions(const CHBList<unsigned> &versions) __asm__("FUN_08720280");
    void responseGetVersions(const CHBList<unsigned> &versions) __asm__("FUN_08720320");
    void responseGetErrors(const CHBList<int> &errors, const CHBList<unsigned char> &counts) __asm__("FUN_087204f0");
    void responseGetLanguages(const CHBList<CHBString> &languages, const unsigned char &current,
                              const unsigned char &target) __asm__("FUN_087205a8");
    void responseGetModules(const CHBList<CHBString> &modules, const CHBList<int> &states,
                            const CHBList<unsigned char> &hardware) __asm__("FUN_08720664");
    void responseGetDevices(const CHBList<CHBString> &devices, const CHBList<int> &states) __asm__("FUN_0872072c");

protected:
    char m_base[0x68];
    CHBString m_summary;
};

class CSPHSwdlDeviceInfoStubDebug : public CSPHSwdlDeviceInfoStub {
public:
    void responseIsDataModule(const int &isDataModule) __asm__("FUN_08632bb4");
    void responseIsNoExclusiveBoloUpdate(const int &isNoExclusiveBoloUpdate) __asm__("FUN_08632c0c");
    void responseGetInfoFilePath(const CHBString &source, const CHBString &destination) __asm__("FUN_08632c64");
    CHBString errorToString(int error) const __asm__("FUN_08632d48");
    CHBString fileResultToString(int result) const __asm__("FUN_08632e38");
    CHBString stateToString(int state) const __asm__("FUN_086330f4");
    CSwdlString versionsToString(const CHBList<unsigned> &versions) const __asm__("FUN_08633324");
    void setSummaryChanged(const CHBString &summary) __asm__("FUN_08632650");
    void requestSetAccessType(const int &type) __asm__("FUN_086326e8");
    void responseGetFileDetails(const int &result, const unsigned &installed, const unsigned &available,
                                const unsigned &target, const int &updated, const int &languageError,
                                const CHBString &file, const CHBString &path) __asm__("FUN_08632fdc");
    void responseGetFileNames(const CHBList<CHBString> &names) __asm__("FUN_086334c8");
    void responseGetAdditionalInfo(const CHBList<int> &info) __asm__("FUN_086336b4");
    void responseGetTargetVersions(const CHBList<unsigned> &versions) __asm__("FUN_086333a8");
    void responseGetVersions(const CHBList<unsigned> &versions) __asm__("FUN_08633438");
    void responseGetErrors(const CHBList<int> &errors, const CHBList<unsigned char> &counts) __asm__("FUN_086338b4");
    void responseGetLanguages(const CHBList<CHBString> &languages, const unsigned char &current,
                              const unsigned char &target) __asm__("FUN_086335c4");
    void responseGetModules(const CHBList<CHBString> &modules, const CHBList<int> &states,
                            const CHBList<unsigned char> &hardware) __asm__("FUN_086339c0");
    void responseGetDevices(const CHBList<CHBString> &devices, const CHBList<int> &states) __asm__("FUN_086337d0");

private:
    int isSelection() const { return m_accessType == 1 || m_accessType == 3; }
    int isSummary() const { return m_accessType == 2 || m_accessType == 4; }

    int m_70;
    int m_accessType;
};

#endif
