#ifndef CGDBTILE_H
#define CGDBTILE_H

#pragma interface

#include "atlasHeapObjects.h"

struct SGdbTileHeader {
    unsigned short m_0;
    unsigned short m_sectionOffset;
    unsigned short m_4;
    unsigned short m_6;
    unsigned short m_stringOffset;
    unsigned short m_10;
};

class CGdbTileContent {
public:
    CGdbTileContent();
    void attach(const void *data, int kind, int version) __asm__("FUN_0924fc94");
    void open() __asm__("FUN_0924fd74");
    const char *data() const { return reinterpret_cast<const char *>(this) + m_header.m_sectionOffset; }
    const char *strings() const { return data() + m_header.m_stringOffset; }

private:
    friend class CGdbTile;

    SGdbTileHeader m_header;
    short m_version;
    char m_kind;
    char m_isPacked;
    char m_column;
    char m_row;
    char m_isLocal;
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
    int m_x;
    int m_y;
};

struct SGdbTileRequest {
    int m_0[52];
    const char *m_data;
    int m_212;
    int m_size;
    int m_220[4];
    short m_236;
    char m_column;
    char m_row;
    int m_x;
    int m_y;
};

class CGdbTile : public CGHeapObject {
public:
    CGdbTile(const SGdbClusterTile *source, CGdbDatabase *database, CGHeapHandle *handle, int left, int bottom, int right, int top, int isShared, int isReplaced);
    virtual ~CGdbTile();
    virtual void object7(CGHeapRequest *request);
    int get_id() const __asm__("FUN_08cabf98");
    int kind() const __asm__("FUN_08cac004") __attribute__((pure));
    int layerNumber() const __asm__("FUN_08cac020");
    int addUserLock() __asm__("FUN_08cac0ec");
    int releaseUserLock() __asm__("FUN_08cac130");
    char *data() { return const_cast<char *>(m_content.data()); }
    const CGdbTileContent *content() const { return &m_content; }
    void stringSizes(int *count, int *size) __asm__("FUN_08cac5bc");
    void indexStrings(char **index, int count, char *text, int size) __asm__("FUN_08cac924");
    int stringSize() __asm__("FUN_08cac560");
    int expandStrings(char *text, int size, CGHeapReference &reference) __asm__("FUN_08cac1e4");
    int string(int id, char *text, int size) __asm__("FUN_08cac2b8");
    char contentKind() const { return m_content.m_kind; }
    int isExpanded() const { return reinterpret_cast<const char *>(this)[15] == 10; }
    CGdbDatabase *database() const { return m_database; }
    CGHeapReference elementBag(int isCreated) __asm__("FUN_08cace90");
    void setNext(CGdbTile *next) __asm__("FUN_08cace14");

private:
    static int createElementBag(const CGHeapReference &reference, int owner);

    enum {
        FirstString = 0x3ff40000
    };

    CGdbTileContent m_content;
    CGdbDatabase *m_database;
    int m_id;
    int m_position;
    unsigned m_size;
    int m_userLocks;
    int m_isReplaced;
    CGHeapHandle m_next;
};

#endif
