#ifndef CGMAPNAMEICONWITHTEXT_H
#define CGMAPNAMEICONWITHTEXT_H

#pragma interface
#include "CGMapNameIcon.h"

struct SGMapNameLabel {
    SGMapNameLabel() {}

    int m_line;
    SGMapNamePoint m_position;
    CGMapNameRect m_rect;
};

struct SGMapNameTileEntry {
    unsigned long long m_tile;
    int m_8[26];
};

struct SGMapNameTileSet {
    unsigned short m_count;
    char m_2[1886];
    SGMapNameTileEntry m_entries[1];

    unsigned short indexOf(unsigned long long tile) const
    {
        unsigned short index = 0;
        while (index < count() && entry(index).m_tile != tile)
            index++;
        if (index >= count())
            index = 0xffff;
        return index;
    }
    const SGMapNameTileEntry &entry(int index) const { return m_entries[index]; }
    bool isValid(unsigned short index) const { return index < m_count; }
    bool hasTile(unsigned short index, unsigned long long tile) const { return m_entries[index].m_tile == tile; }
    unsigned short count() const { return m_count; }
};

class CGMapNameIconWithText : public CGMapNameIcon {
public:
    CGMapNameIconWithText(SGMapNameSource *source);
    virtual ~CGMapNameIconWithText();
    virtual void addCollisions(CGMapCollision *collision) __asm__("FUN_0929a91c");
    virtual void draw(CGMapNameDrawContext *context, int pass, int isAll, void *target) __asm__("FUN_0929b018");
    virtual void move(const SGMapNamePoint &offset) __asm__("FUN_0929ad4c");
    virtual void boundingRect(CGMapNameRect &rect, CGMapNameContext *view) __asm__("FUN_0929ae44");
    virtual void release(CGMapNameDrawContext *context) __asm__("FUN_0929a64c");
    virtual int releaseImages(CGMapNameContext *view, const SGMapNamePoint &offset, CGMapNameDrawContext *context, void *target, int mode) __asm__("FUN_0929a6c8");
    virtual unsigned id();
    virtual void trace() __asm__("FUN_0929adb8");
    virtual int placeText(CGMapNameContext *view, int changes, CGMapNameDrawContext *context, int scale, int isForced, int mode, int line, int isFixed);
    virtual int show(CGMapNameContext *view, int changes, const SGMapNameSource &source, int kinds, CGMapNameDrawContext *context, int mode, int isForced, int isFixed) __asm__("FUN_0929aa74");
    virtual int collectText(CGMapNameContext *view, const SGMapNamePoint &point, int radius, void *result) __asm__("FUN_0929ac60");
    virtual int addResult(CGMapNameContext *view, void *result, const SGMapNamePoint &point) __asm__("FUN_0929bc64");
    virtual void setText(CGMapNameContext *view, const SGMapNameSource &source) __asm__("FUN_0929a5e8");
    virtual void textBounds(SGMapNamePoint *from, SGMapNamePoint *to, SGMapNamePoint *anchor) __asm__("FUN_0929a8ac");
    int check(CGMapCollision *collision, int ignored, int isExact) __asm__("FUN_0929a7c4");
    void textRect(CGMapNameRect *rect) __asm__("FUN_0929aedc");
    void updateTextScale(CGMapNameContext *view) __asm__("FUN_0929af94");

private:
    CGMapStyleCityIcon *cityStyle() const { return static_cast<CGMapStyleCityIcon *>(m_style); }
    unsigned char labelCount() const { return m_labelCount; }

    int m_isWithoutFace;
    CGMapNameText *m_text;
    SGMapNameLabel m_labels[2];
    unsigned char m_labelCount;
    SGMapNamePoint m_textOffsets[2];
    unsigned m_id;
    unsigned m_textPriority;
    float m_textScale;
    CGMapStyleTexture m_texture;
    int m_textLine;
    int m_textStyle;
};

#endif
