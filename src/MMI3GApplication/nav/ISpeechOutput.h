#ifndef NAV_ISPEECHOUTPUT_H
#define NAV_ISPEECHOUTPUT_H

class ISpeechOutput {
public:
    virtual void stop() = 0;
    virtual void v4() = 0;
    virtual void speakPhrase(int phrase, int variant) = 0;
    virtual void speakNumber(int number) = 0;
    virtual void speakDistance(int distance, int unit) = 0;
    virtual int isPhaseSpoken(int part) = 0;
    virtual void speakTurn(int turn) = 0;
    virtual void speakLane(int lane) = 0;
    virtual void setPhrase(int phrase) = 0;
    virtual void speakStreet(int street, int part) = 0;
    virtual int isIdle() = 0;
    virtual void speakHour(signed char hour) = 0;
    virtual void speakMinute(signed char minute) = 0;
    virtual void speakRoad(short road, int part) = 0;
    virtual int speakSignpost(const char *text) = 0;
    virtual void speakExit(int exit, int part) = 0;
    virtual void setWaypoint(bool isWaypoint) = 0;
    virtual void speakStreetNumber(short number) = 0;
    virtual void spell(const char *text) = 0;
    virtual void speakPrefix(int prefix) = 0;
    virtual void speakSegment(int id) = 0;
    virtual void speakExitNumber(short number) = 0;
    virtual void setNumbering(int numbering) = 0;
    virtual void speakStreetKind(int kind) = 0;
    virtual void finishAt(int time) = 0;
    virtual void setLast(int isLast) = 0;
};

extern ISpeechOutput *speechOutput __asm__("d_09cb3f58");

#endif
