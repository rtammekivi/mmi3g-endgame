#ifndef CLWTSDSDATACOLLECTORSTRTILES_H
#define CLWTSDSDATACOLLECTORSTRTILES_H

#pragma interface

#include "CLwtSDSDataCollector.h"
#include "CLwtSDSFileIO.h"
#include "lwtPosition.h"

struct SLwtTileHeader {
    enum { Magic = 0x6032007 };

    int m_magic;
    int m_format;
    int m_tileWidth;
    int m_tileHeight;
    int m_firstColumn;
    int m_columnAmount;
    int m_firstRow;
    int m_rowAmount;
    int m_offset;
    int m_criteria;
};

struct SLwtTileSpiral {
    int m_isTurning;
    int m_corner;
    int m_step;
    int m_x;
    int m_y;
};

class CLwtSDSDataCollectorStrTiles : public ILwtSDSDataCollector {
public:
    enum { DefaultRadius = 10000, DefaultSize = 50000 };

    CLwtSDSDataCollectorStrTiles(const SLwtPosition &position, const char *language, int radius, int maximumSize);
    virtual ~CLwtSDSDataCollectorStrTiles();
    virtual int getData(int type, char *buffer, int size) __asm__("FUN_08f20f80");
    virtual int moveToFirst() __asm__("FUN_08f21204");
    virtual int moveToNext() __asm__("FUN_08f21598");

    int isAvailable() __asm__("FUN_08f20d68");
    int getTotalSize() __asm__("FUN_08f20da0");
    unsigned getEstimatedSize() const __asm__("FUN_08f21664");

private:
    int createSCLFileName(char *name, unsigned size, int isPhoneme) __asm__("FUN_08f20ddc");
    int readTileSize(int column, int row) __asm__("FUN_08f20fe0");
    int readTileHeaderFromBinary() __asm__("FUN_08f21044");
    int openTileIndex() __asm__("FUN_08f2115c");
    void turn() __asm__("FUN_08f21308");
    int moveToNextTile() __asm__("FUN_08f214b0");

    unsigned m_index;
    const char *m_language;
    char m_name[1024];
    SLwtPosition m_position;
    unsigned m_radius;
    int m_tileExtent;
    unsigned m_maximumSize;
    unsigned m_distance;
    unsigned m_size;
    SLwtTileHeader m_header;
    CLwtSDSFileIO m_file;
    int m_column;
    int m_row;
    int m_firstRing;
    int m_ring;
    unsigned m_direction;
    int m_x;
    int m_y;
    SLwtTileSpiral m_spiral;
};

#endif
