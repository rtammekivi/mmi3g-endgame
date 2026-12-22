#ifndef NAV_ISPEECHOUTPUT_H
#define NAV_ISPEECHOUTPUT_H

class ISpeechOutput {
public:
    virtual void stop() = 0;
    virtual void v4() = 0;
    virtual void speakPhrase(int phrase, int variant) = 0;
    virtual void speakNumber(int number) = 0;
    virtual void v16() = 0;
    virtual void v20() = 0;
    virtual void v24() = 0;
    virtual void v28() = 0;
    virtual void v32() = 0;
    virtual void v36() = 0;
    virtual int isIdle() = 0;
};

extern ISpeechOutput *speechOutput __asm__("d_09cb3f58");

#endif
