#ifndef CGWAVEPLAYERWRAPPER_H
#define CGWAVEPLAYERWRAPPER_H

#pragma interface

#include "CGWavePlayerConfig.h"

class CGWavePlayerDevImpl {
public:
    CGWavePlayerDevImpl(unsigned char instanceId, CWaveHWConfig &config);
    virtual ~CGWavePlayerDevImpl();
    void start() __asm__("FUN_0854761c");

private:
    int m_4[154];
};

class CWavePlayerMap {
public:
    CWavePlayerMap();
    ~CWavePlayerMap();
    int count() const { return m_count; }
    int find(const unsigned char &instanceId) const __asm__("FUN_085439b0");
    CGWavePlayerDevImpl *&at(int position) __asm__("FUN_08543788");
    int insert(const unsigned char &instanceId, CGWavePlayerDevImpl *const &player) __asm__("FUN_08543dd8");

private:
    int m_count;
    int m_data[6];
};

class CMOSTServiceProvider {
public:
    CMOSTServiceProvider();
    virtual ~CMOSTServiceProvider();

private:
    int m_4[4];
};

class CMOSTServiceObserver {
public:
    CMOSTServiceObserver();
    virtual ~CMOSTServiceObserver();

private:
    int m_4[26];
};

class CGWavePlayerWrapper : public CMOSTServiceProvider, public CMOSTServiceObserver {
public:
    CGWavePlayerWrapper(const void *configuration);
    virtual ~CGWavePlayerWrapper();

private:
    CWavePlayerMap m_players;
    CGWavePlayerConfig m_config;
};

#endif
