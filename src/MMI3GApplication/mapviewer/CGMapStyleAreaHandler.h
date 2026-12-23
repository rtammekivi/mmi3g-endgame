#ifndef CGMAPSTYLEAREAHANDLER_H
#define CGMAPSTYLEAREAHANDLER_H

#pragma interface
#include "CGMapStyleContext.h"

struct SGMapElementAttribute {
    unsigned short m_reserved;
    unsigned short m_type;
    unsigned char m_4[14];
    signed char m_class;
};

class CGMapDrawContext;

class CGMapStyleArea {
public:
    CGMapStyleArea(CGMapStyleContext *context, unsigned short type, int isHeight);
    virtual ~CGMapStyleArea();
    virtual void style2();
    virtual void style3();
    virtual int hasTwoPasses();
    void load(int isStyleChanged, int scale, int isForced, int mode) __asm__("FUN_0927da5c");
    int setNaming(int isEnabled) __asm__("FUN_0927dc04");
    void setPass(int pass) __asm__("FUN_0927dccc");

private:
    int m_reserved[11];
};

class CGMapStyleAreaHandler {
public:
    ~CGMapStyleAreaHandler();
    void loadAreas() __asm__("FUN_0927203c");
    void update(int isStyleChanged, int scale, int isForced, int mode) __asm__("FUN_09272170");
    CGMapStyleArea &area(const SGMapElementAttribute *attribute, int height) __asm__("FUN_09272200");
    int setNaming(int type, int isEnabled) __asm__("FUN_09272344");
    void setPass(int pass) __asm__("FUN_092723c4");
    int areaCount() const { return m_areaCount; }
    unsigned heightCount() const { return m_heightCount; }
    unsigned textureCount() const { return m_textureCount; }

private:
    enum { AreaCount = 17, HeightType = 16, FirstType = 16 };

    CGMapStyleContext *m_context;
    CGMapStyleArea *m_areas;
    int m_areaCount;
    CGMapStyleArea *m_heightAreas;
    const unsigned *m_heights;
    unsigned m_heightCount;
    unsigned *m_textures;
    unsigned m_textureCount;
    const unsigned *m_icons;
    int m_pass;
};

#endif
