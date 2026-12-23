#ifndef ACDTRIP_H
#define ACDTRIP_H

#pragma interface
#include "SotPositionQueue.h"
#include "SotAcdCDRead.h"
#include "SotAcdSign.h"
#include "SotVectorInfo.h"

struct SotAcdMessage {
    int m_state;
    SotAcdPosition m_position;
    int m_segment;
    char m_20[10];
    short m_heading;
    int m_32[15];
};

struct SotAcdWarning {
    SotAcdListEntry m_entry;
    int m_distance;
};

class AcdTrip : public SotMessageBase {
public:
    AcdTrip();
    virtual ~AcdTrip();
    virtual int start(SotNavigation *navigation);
    virtual void publish();
    int insertChunk(const SotAcdChunkData *data) __asm__("FUN_08f3d3cc");
    void startReload(const SotAcdPosition *position) __asm__("FUN_08f3d610");
    void readChunks() __asm__("FUN_08f3d6f4");
    void update() __asm__("FUN_08f3d880");

private:
    SotAcdCDConfig m_config;
    int m_files[8];
    SotAcdList m_list;
    SotAcdCDRead m_reader;
    SotAcdMessage m_message;
    SotAcdWarning m_warning;
    SotAcdListEntry m_lastWarning;
    SotVectorInfo m_vectorInfo;
};

#endif
