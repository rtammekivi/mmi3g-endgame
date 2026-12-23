#ifndef CNETBLOCKFBLOCK_H
#define CNETBLOCKFBLOCK_H

#pragma interface

#include "CMostFblockRegistry.h"

class CMostDeviceFblock {
public:
    CMostDeviceFblock(int id, int instance, int client, void *control, void *reserved);
    virtual ~CMostDeviceFblock();

private:
    int m_4[45];
};

class CNetBlockFblock : public CMostDeviceFblock {
public:
    CNetBlockFblock(unsigned char id, int instance, int client, void *control);
    virtual ~CNetBlockFblock();

private:
    int m_state;
};

#endif
