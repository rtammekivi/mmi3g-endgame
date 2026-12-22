#ifndef CNAVEXDEVICELOCATIONINPUT_H
#define CNAVEXDEVICELOCATIONINPUT_H

#pragma interface

#include "CNavExDeviceFunctions.h"

class CNavExDeviceLocationInputClient {
public:
    CNavExDeviceLocationInputClient();
    virtual ~CNavExDeviceLocationInputClient();

private:
    int m_4[40];
};

class CNavExDeviceLocationInput {
public:
    CNavExDeviceLocationInput(int instance);
    virtual ~CNavExDeviceLocationInput();
    void responseLI_ValueListGet(const CMostHandle &handle, const unsigned char &state, const int &start, const CNavTextList &values, const CNavByteList &options) __asm__("FUN_08e2676c");
    int requestLI_SelectionCriteriaDescription(const CMostHandle &handle, int &language) __asm__("FUN_08e24dd8");
    int requestLI_SelectionCriteria(const CMostHandle &handle, CNavLocationCriteria &criteria) __asm__("FUN_08e24e28");
    int requestLI_LocationDescriptionTransform(const CMostHandle &handle, CNavLocationCriteria &criteria) __asm__("FUN_08e24f00");
    int requestLI_ValueSpellGet(const CMostHandle &handle, CNavLocationCriteria &criteria) __asm__("FUN_08e25238");
    int requestLI_ValueDetailGet(const CMostHandle &handle, CNavLocationCriteria &criteria) __asm__("FUN_08e25318");
    int requestLI_ValueCountGet(const CMostHandle &handle, CNavLocationCriteria &criteria, int &type) __asm__("FUN_08e24fe0");
    int requestLI_ValueListGet(const CMostHandle &handle, CNavLocationCriteria &criteria, int &start, unsigned char &count, unsigned char &mode) __asm__("FUN_08e250f8");
    int requestLI_TryBestMatch(const CMostHandle &handle, unsigned char &mode, CNavLocationCriteria &criteria) __asm__("FUN_08e253f8");
    int requestLI_TryBestMatchPlus(const CMostHandle &handle, int &start, int &count, int &type, unsigned char &mode, unsigned char &sorting, int &flags, CNavLocationCriteria &criteria) __asm__("FUN_08e25504");
    int requestSDS_PrepareList(CNavLocationCriteria &criteria, CHBString &name) __asm__("FUN_08e256bc");
    int requestSDS_GetListInfo(CNavLocationCriteria &criteria, CHBString &name, CHBString &language) __asm__("FUN_08e25794");
    bool requestSDS_TranslateList(CNavTextList &entries, CHBString &name, CHBString &fromLanguage, CHBString &toLanguage) __asm__("FUN_08e2697c");
    void responseLI_SelectionCriteriaDescription(const CMostHandle &handle, int description) __asm__("FUN_08e2587c");
    void responseLI_SelectionCriteria(const CMostHandle &handle, const CNavWritable &criteria) __asm__("FUN_08e25948");
    void responseLI_LocationDescriptionTransform(const CMostHandle &handle, const CNavWritable &location) __asm__("FUN_08e25a3c");
    void responseLI_ValueDetailGet(const CMostHandle &handle, const CNavWritable &detail) __asm__("FUN_08e25d48");
    void responseLI_ValueCountGet(const CMostHandle &handle, const int &count, const int &state) __asm__("FUN_08e25b30");
    void responseLI_ValueSpellGet(const CMostHandle &handle, const CHBString &spelling, const CHBString &characters, const int &count) __asm__("FUN_08e25c28");
    void responseLI_TryBestMatchPlus(const CMostHandle &handle, const int &start, const int &count, const int &total, const int &type, const unsigned char &state, const CNavDataBuffer &matches) __asm__("FUN_08e25e54");
    void responseLI_TryBestMatch(const CMostHandle &handle, const unsigned char &state, const CNavMatchedLocation &location, const CNavByteList &qualities) __asm__("FUN_08e265e0");
    void unregisterClients() __asm__("FUN_08e26078");
    void responseSDS_TranslateList(int target, const CNavTextList &entries) __asm__("FUN_08e2629c");
    void responseSDS_GetListInfo(int target, const CNavTextList &entries) __asm__("FUN_08e263a4");
    void responseSDS_ListStatus(const int &state, const int &type, const int &start, int count, const CNavTextList &entries) __asm__("FUN_08e264ac");

private:
    void registerClients() __asm__("FUN_08e25fe0");

    CNavExDeviceLocationInputClient m_client;
    unsigned char m_instance;
    CNavExRemoteDevice *m_device;
    CNavDataBuffer m_buffer;
};

#endif
