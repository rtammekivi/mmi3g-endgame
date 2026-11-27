/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBAddressD1Ev=0x0806b194 _ZN11CDvdRequestC1ERK10CHBAddressi=0x0845aa18 _Znwj=0x0807e738 */
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

struct CDvdParams {
    CDvdLanguage m_menuLanguage;
    int m_audioStream;
    int m_subtitle;
    int m_12;
    int m_kind;
    CDvdLanguage m_language;
    int m_key;
    char m_28[16];

    void setMenuLanguage(const CDvdLanguage &language) { m_menuLanguage = language; }
    void setKind(const int &kind) { m_kind = kind; }
    void setLanguage(const CDvdLanguage &language) { m_language = language; }
    void setKey(const int &key) { m_key = key; }
};

struct CDvdRequest {
    CDvdRequest(const CHBAddress &sender, int code);

    char m_0[56];
    CDvdParams m_params;
};

CDvdRequest *CPDvdPlayer::newRequest(int code)
{
    CHBAddress sender = address();
    return new CDvdRequest(sender, code);
}

void CPDvdPlayer::setMenuLanguage(const CDvdLanguage &language)
{
    CDvdRequest *request = newRequest(4);
    CDvdParams &params = request->m_params;
    params.setMenuLanguage(language);
    post(request);
}

void CPDvdPlayer::setLanguage(int kind, const CDvdLanguage &language)
{
    CDvdRequest *request = newRequest(6);
    CDvdParams &params = request->m_params;
    params.setKind(kind);
    params.setLanguage(language);
    post(request);
}

void CPDvdPlayer::sendKey(const int &key)
{
    CDvdRequest *request = newRequest(5);
    CDvdParams &params = request->m_params;
    params.setKey(key);
    post(request);
}
