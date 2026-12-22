#ifndef CNAVEXLOGDEVLOCATIONINPUT_H
#define CNAVEXLOGDEVLOCATIONINPUT_H

#pragma interface

#include "CNavExLogdevFunctions.h"

class CNavExLogdevLocationInputClient {
public:
    CNavExLogdevLocationInputClient();
    virtual ~CNavExLogdevLocationInputClient();
    void setSession(int session) { m_session = session; }
    void clearSession() { m_session = 0; }

private:
    int m_4[32];
    unsigned short m_session;
};

class CNavExLogdevLocationInput {
public:
    CNavExLogdevLocationInput(int instance);
    virtual ~CNavExLogdevLocationInput();
    int requestLI_SelectionCriteriaDescriptionStart(const CNavWritable &criteria) __asm__("FUN_08e2e2f0");
    int requestLI_LocationDescriptionTransformStart(const CNavWritable &criteria) __asm__("FUN_08e2e3d4");
    int requestLI_ValueCountGetStart(const CNavWritable &criteria, const int &type) __asm__("FUN_08e2e4b8");
    int requestLI_ValueListGetStart(const CNavWritable &criteria, const int &start, const unsigned char &count, const unsigned char &mode) __asm__("FUN_08e2e5b0");
    int requestLI_ValueSpellGetStart(const CNavWritable &criteria) __asm__("FUN_08e2e6c4");
    int requestLI_ValueDetailGetStart(const CNavWritable &criteria) __asm__("FUN_08e2e7a8");
    int requestLI_TryBestMatchStart(const unsigned char &mode, const CNavWritable &criteria) __asm__("FUN_08e2e88c");
    int requestLI_TryBestMatchPlusStart(int start, int count, int total, unsigned char mode, unsigned char sorting, int flags, const CNavWritable &criteria) __asm__("FUN_08e2e994");
    void requestSDS_PrepareList(const CNavWritable &criteria, const CHBString &name) __asm__("FUN_08e2eaf8");
    void requestSDS_GetListInfo(const CNavWritable &criteria, const CHBString &name, const CHBString &language) __asm__("FUN_08e2ebd8");
    void requestSDS_TranslateList(const CNavTextList &entries, const CHBString &name, const CHBString &fromLanguage, const CHBString &toLanguage) __asm__("FUN_08e2f450");
    void responseLI_SelectionCriteriaDescription(int session, CHBString &description, int isLast) __asm__("FUN_08e2ecc4");
    int responseLI_SelectionCriteria(int session, CNavLocationCriteria &criteria, int isLast) __asm__("FUN_08e2ed2c");
    int responseLI_LocationDescriptionTransformResult(int session, CNavLocationCriteria &criteria, int isLast) __asm__("FUN_08e2edc0");
    int responseLI_ValueCountGet(int session, int &count, int &state, int isLast) __asm__("FUN_08e2ee54");
    int responseLI_ValueSpellGet(int session, CHBString &spelling, CHBString &characters, int &count, int isLast) __asm__("FUN_08e2eee0");
    int responseLI_ValueDetailGet(int session, CNavLocationCriteria &detail, int isLast) __asm__("FUN_08e2ef88");
    int responseLI_TryBestMatchPlus(int session, int &start, int &count, int &total, int &type, unsigned char &state, CNavMatchList &matches, int isLast) __asm__("FUN_08e2f078");
    bool responseSDS_TranslateList(CNavTextList &entries) __asm__("FUN_08e2f5ec");
    bool responseSDS_GetListInfo(CNavTextList &entries) __asm__("FUN_08e2f720");
    bool getLI_ValueListGetStatus(int &state, int &type, int &start, int &count, CNavTextList &entries) __asm__("FUN_08e2f838");
    int responseLI_TryBestMatch(int session, unsigned char &state, CNavMatchedLocation &location, CNavByteList &qualities, int isLast) __asm__("FUN_08e2f98c");
    bool responseLI_ValueListGet(int session, unsigned char &state, int &start, CNavTextList &values, CNavByteList &options, int isLast) __asm__("FUN_08e2fb04");

private:
    void registerClients() __asm__("FUN_08e2f170");

    CNavExLogdevLocationInputClient m_client;
    unsigned char m_instance;
    CNavExLogicalDevice *m_device;
    CNavDataBuffer m_buffer;
    int m_session;
};

#endif
