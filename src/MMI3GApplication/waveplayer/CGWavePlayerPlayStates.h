#ifndef CGWAVEPLAYERPLAYSTATES_H
#define CGWAVEPLAYERPLAYSTATES_H

#pragma interface

#include "CGWavePlayerDevImpl.h"

enum {
    STATE_STOPPED = 12,
    STATE_PAUSED = 13,
    STATE_ABORTED = 14,
    STATE_PLAYING = 15,
    STATE_REQUEST_PLAY = 16,
    STATE_REQUEST_STOP = 17,
    STATE_REQUEST_PAUSE = 18,
    STATE_REQUEST_ABORT = 19
};

enum { ACTION_STOP = 0, ACTION_PAUSE = 1, ACTION_PLAY = 2, ACTION_ABORT = 3 };

class CGWavePlayerStopped : public CGWavePlayerPlayStates {
public:
    CGWavePlayerStopped(CGWavePlayerDevImpl *player);
    virtual CGWavePlayerState *transitTo(int state) __asm__("FUN_08550f9c");
    virtual void processWavePlay(SMOSTMessage *msg) __asm__("FUN_08550df0");
};

class CGWavePlayerPlaying : public CGWavePlayerPlayStates {
public:
    CGWavePlayerPlaying(CGWavePlayerDevImpl *player);
    virtual CGWavePlayerState *transitTo(int state) __asm__("FUN_085503cc");
    virtual void processWavePlay(SMOSTMessage *msg) __asm__("FUN_085500e4");
};

class CGWavePlayerRequestPlay : public CGWavePlayerPlayStates {
public:
    CGWavePlayerRequestPlay(CGWavePlayerDevImpl *player);
    virtual void entry(CGWavePlayerState *previous) __asm__("FUN_08550848");
    virtual CGWavePlayerState *transitTo(int state) __asm__("FUN_08550908");
    virtual void processWavePlayFinish(int reason) __asm__("FUN_0855074c");
    virtual void processWavePlay(SMOSTMessage *msg) __asm__("FUN_085509f0");
    virtual void processWaveSetUp(SMOSTMessage *msg) __asm__("FUN_085505cc");
    virtual void processWaveSynthesizer(SMOSTMessage *msg) __asm__("FUN_0855068c");

private:
    CGWavePlayerState *m_previous;
};

class CGWavePlayerRequestStop : public CGWavePlayerPlayStates {
public:
    CGWavePlayerRequestStop(CGWavePlayerDevImpl *player);
    virtual CGWavePlayerState *transitTo(int state) __asm__("FUN_0854fe44");
    virtual void processWavePlay(SMOSTMessage *msg) __asm__("FUN_0854fa88");
    virtual void processWaveSetUp(SMOSTMessage *msg) __asm__("FUN_0854fc24");
    virtual void processWaveSynthesizer(SMOSTMessage *msg) __asm__("FUN_0854fcf0");

private:
    CGWavePlayerState *m_previous;
};

class CGWavePlayerPaused : public CGWavePlayerPlayStates {
public:
    CGWavePlayerPaused(CGWavePlayerDevImpl *player);
};

class CGWavePlayerAborted : public CGWavePlayerPlayStates {
public:
    CGWavePlayerAborted(CGWavePlayerDevImpl *player);
};

class CGWavePlayerRequestPause : public CGWavePlayerPlayStates {
public:
    CGWavePlayerRequestPause(CGWavePlayerDevImpl *player);

private:
    CGWavePlayerState *m_previous;
};

class CGWavePlayerRequestAbort : public CGWavePlayerPlayStates {
public:
    CGWavePlayerRequestAbort(CGWavePlayerDevImpl *player);

private:
    CGWavePlayerState *m_previous;
};

#endif
