#ifndef CGWAVEPLAYERDEVICESTATES_H
#define CGWAVEPLAYERDEVICESTATES_H

#pragma interface

#include "CGWavePlayerDevImpl.h"

enum {
    STATE_DEALLOCATED = 4,
    STATE_REQUEST_DEALLOCATE = 5,
    STATE_DEALLOCATE_CHANNELS = 6,
    STATE_DEINIT_DEVICE = 7,
    STATE_ALLOCATED = 8,
    STATE_REQUEST_ALLOCATE = 9,
    STATE_ALLOCATE_CHANNELS = 10,
    STATE_INIT_DEVICE = 11
};

class CGWavePlayerChannelsAvailable : public CGWavePlayerState {
public:
    CGWavePlayerChannelsAvailable(CGWavePlayerDevImpl *player);

private:
    CGWavePlayerDevImpl *m_player;
};

class CGWavePlayerChannelsNotAvailable : public CGWavePlayerState {
public:
    CGWavePlayerChannelsNotAvailable(CGWavePlayerDevImpl *player);

private:
    CGWavePlayerDevImpl *m_player;
};

class CGWavePlayerInitDevice : public CGWavePlayerState {
public:
    CGWavePlayerInitDevice(CHBGWavePlayer *player);

private:
    CHBGWavePlayer *m_player;
};

class CGWavePlayerDeInitDevice : public CGWavePlayerState {
public:
    CGWavePlayerDeInitDevice(CHBGWavePlayer *player);

private:
    CHBGWavePlayer *m_player;
};

class CGWavePlayerAllocateState : public CGWavePlayerState {
protected:
    CGWavePlayerDevImpl *m_player;
    CGWavePlayerState *m_deInitDevice;
    CGWavePlayerState *m_channelsNotAvailable;
    CGWavePlayerState *m_stopped;
};

class CGWavePlayerAllocated : public CGWavePlayerAllocateState {
public:
    CGWavePlayerAllocated(CGWavePlayerDevImpl *player, CGWavePlayerState *deInitDevice,
                          CGWavePlayerState *channelsNotAvailable, CGWavePlayerState *stopped);
};

class CGWavePlayerDeallocated : public CGWavePlayerAllocateState {
public:
    CGWavePlayerDeallocated(CGWavePlayerDevImpl *player, CGWavePlayerState *deInitDevice,
                            CGWavePlayerState *channelsNotAvailable, CGWavePlayerState *stopped);
};

class CGWavePlayerRequestAllocate : public CGWavePlayerAllocateState {
public:
    CGWavePlayerRequestAllocate(CGWavePlayerDevImpl *player, CGWavePlayerState *deInitDevice,
                                CGWavePlayerState *channelsNotAvailable, CGWavePlayerState *stopped);
};

class CGWavePlayerRequestDeallocate : public CGWavePlayerAllocateState {
public:
    CGWavePlayerRequestDeallocate(CGWavePlayerDevImpl *player, CGWavePlayerState *deInitDevice,
                                  CGWavePlayerState *channelsNotAvailable, CGWavePlayerState *stopped);
};

#endif
