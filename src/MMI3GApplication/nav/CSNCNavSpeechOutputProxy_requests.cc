/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CNavDeviceSpeechOutputCtrl.h"
#include "requestValue.h"

struct CSNCNavSpeechOutputParameters {
    CNavSpeechLanguage m_language;
    CMostHandle m_handle;
    unsigned char m_20;
    unsigned short m_speaker;
    unsigned short m_volume;
    CHBString m_text;
};

struct CSNCNavSpeechOutputMessage : public CHBRequestMessage {
    CSNCNavSpeechOutputParameters m_parameters;
};

void CSNCNavSpeechOutputProxy::setLanguage(const CMostHandle &handle, const CNavSpeechLanguage &language)
{
    CSNCNavSpeechOutputMessage *message = createMessage(1);
    CSNCNavSpeechOutputParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_language = language;
    post(message);
}

void CSNCNavSpeechOutputProxy::testSpeech(const CMostHandle &handle, const unsigned short speaker, const unsigned short volume, const CHBString &text)
{
    CSNCNavSpeechOutputMessage *message = createMessage(5);
    CSNCNavSpeechOutputParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_speaker = requestValue(speaker);
    parameters.m_volume = requestValue(volume);
    parameters.m_text = text;
    post(message);
}
