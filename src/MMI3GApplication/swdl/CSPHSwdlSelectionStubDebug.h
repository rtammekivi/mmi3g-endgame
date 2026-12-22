#ifndef CSPHSWDLSELECTIONSTUBDEBUG_H
#define CSPHSWDLSELECTIONSTUBDEBUG_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"
#include "CHBTrace.h"

struct CSwdlLameClient {
    unsigned short id() const { return m_id; }

    CHBString m_name;
    unsigned short m_id;
};

template <> const char &CHBList<char>::operator[](int i) const;
template <> const unsigned char &CHBList<unsigned char>::operator[](int i) const;
template <> const int &CHBList<int>::operator[](int i) const;
template <> const CHBString &CHBList<CHBString>::operator[](int i) const;
template <> const CSwdlLameClient &CHBList<CSwdlLameClient>::operator[](int i) const;

template <class T> inline const T &item(const CHBList<T> &list, int i)
{
    return list[i];
}

bool operator==(const CHBList<int> &a, const CHBList<int> &b) __asm__("FUN_0860e960");
int equalLameClients(const CHBList<CSwdlLameClient> &a, const CHBList<CSwdlLameClient> &b) __asm__("FUN_08631604");

class CSPHSwdlSelectionStub {
public:
    void responseSetFinalizeTarget(const int &target, const long long &required, const long long &available,
                                   const long long &total) __asm__("FUN_08729f2c");
    void responseGetFinalizeTargets(const CHBList<int> &targets) __asm__("FUN_08729ffc");
    void responseCheckSingleFsc(const unsigned &fsc, const int &result) __asm__("FUN_0872a324");
    void responseGetPublicKey(const CHBList<unsigned char> &key, const int &valid) __asm__("FUN_0872a3c8");
    void responseGetIncompatibleDevices(const CHBList<CHBString> &devices, const CHBList<CHBString> &reasons)
        __asm__("FUN_0872a70c");
    void responseSetMedium(const int &result, const CHBString &info, const CHBList<CHBString> &releases)
        __asm__("FUN_0872a9b0");
    void responseGetMedia(const CHBList<int> &media) __asm__("FUN_0872ab20");
    void setSoftwareEnabling(const CHBList<int> &enabled) __asm__("FUN_0872b40c");
    void setLameClients(const CHBList<CSwdlLameClient> &clients) __asm__("FUN_0872b46c");

protected:
    char m_base[0x6c];
    CHBList<CSwdlLameClient> m_lameClients;
    CHBList<int> m_softwareEnabling;
    char m_90[0x78];
    int m_lameClientsState;
    int m_softwareEnablingState;
};

class CSPHSwdlSelectionStubDebug : public CSPHSwdlSelectionStub {
public:
    CHBString mediumToString(int medium) const __asm__("FUN_0862f79c");
    void responseCheckSingleFsc(const unsigned &fsc, const int &result) __asm__("FUN_08630118");
    void responseSetFinalizeTarget(const int &target, const long long &required, const long long &available,
                                   const long long &total) __asm__("FUN_08630240");
    void requestSetMedium(const int &medium) __asm__("FUN_08630440");
    void requestSetFinalizeTarget(const int &target) __asm__("FUN_08630ab0");
    void requestDecryptFile(const CHBString &source, const CHBString &target, const CHBList<char> &key)
        __asm__("FUN_08630b1c");
    void requestEncryptFile(const CHBString &source, const CHBString &target, const CHBList<char> &key)
        __asm__("FUN_08630bc8");
    void requestCheckSignature(const CHBString &file, const CHBList<unsigned char> &signature, const int &offset,
                               const int &length) __asm__("FUN_08630c74");
    void responseGetPublicKey(const CHBList<unsigned char> &key, const int &valid) __asm__("FUN_08630d2c");
    void responseGetFinalizeTargets(const CHBList<int> &targets) __asm__("FUN_08630ec0");
    void responseGetMedia(const CHBList<int> &media) __asm__("FUN_08630f74");
    void setSoftwareEnabling(const CHBList<int> &enabled) __asm__("FUN_0863119c");
    void responseGetIncompatibleDevices(const CHBList<CHBString> &devices, const CHBList<CHBString> &reasons)
        __asm__("FUN_086312c0");
    void responseSetMedium(const int &result, const CHBString &info, const CHBList<CHBString> &releases)
        __asm__("FUN_08631394");
    void setLameClients(const CHBList<CSwdlLameClient> &clients) __asm__("FUN_08631630");
};

#endif
