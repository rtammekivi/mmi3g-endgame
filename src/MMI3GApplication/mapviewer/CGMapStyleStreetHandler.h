#ifndef CGMAPSTYLESTREETHANDLER_H
#define CGMAPSTYLESTREETHANDLER_H

#pragma interface
#include "CGMapStyleStreet.h"

struct SGMapStreet {
    enum { TypeRoute = 1, TypeStreet = 3 };
    enum { FlagIPD = 1 };

    enum { DirectionForward = 8, DirectionBackward = 9 };
    enum { FormBridge = 2, FormTunnel = 3, FormRamp = 4 };


    short m_type;
    unsigned short m_class;
    unsigned short m_subClass;
    unsigned short m_direction;
    unsigned short m_8[8];
    struct {
        unsigned char m_group : 2;
    } m_lanes;
    unsigned char m_25;
    unsigned char m_form;
    unsigned char m_isControlled;
    unsigned char m_28[2];
    char m_flags;
};

struct SGMapStreetRule {
    unsigned m_value;
    unsigned m_style;
    unsigned m_mask;
};

class CGMapStyleStreetRules {
public:
    enum { ClassCount = 8 };

    enum { RowSize = 2048 };

    struct Row {
        CGMapStyleStreet *m_styles[RowSize];
    };

    ~CGMapStyleStreetRules();
    void setClassCount(int count) __asm__("FUN_092693f8");
    CGMapStyleStreet *find(const SGMapStreet *street, int isExact) const __asm__("FUN_09269458");
    void add(const SGMapStreetRule *rules, int count, CGMapStyleStreet **styles) __asm__("FUN_092695e0");

private:
    enum { Ramp = 16, Controlled = 32, Bridge = 64, Tunnel = 128 };

    static int indexOf(int subClass, const SGMapStreet *street, int direction)
    {
        return (subClass * 64 + street->m_lanes.m_group) * 4 + direction;
    }
    void set(CGMapStyleStreet *style, int streetClass, int subClass, int isTunnel, int isBridge, int isControlled, int isRamp, int group,
             int direction) __asm__("FUN_0926959a");

    Row *m_rows;
    int m_count;
};

class CGMapStyleTrail {
public:
    CGMapStyleTrail(CGMapPointContext *context, int index);
    void update(int isStyleChanged, int scale, int isForced, int isDefault) __asm__("FUN_0927131c");
    int enableLine(int isEnabled) __asm__("FUN_092716cc");

private:
    int m_0[11];
};

class CGMapStyleStreetHandler {
public:
    enum { Type_Street = 1, Type_IPD = 10, Type_Trail = 54 };
    enum { StyleCount = 14, DefaultClass = 11 };

    ~CGMapStyleStreetHandler();
    void update(int isStyleChanged, int scale, bool isForced, int isDefault) __asm__("FUN_09268cbc");
    CGMapStyleStreet *style(const SGMapStreet *street) __asm__("FUN_09268db4");
    CGMapStyleTrail *trail(int index) __asm__("FUN_09268ed0");
    int enableLine(int type, int index, int isEnabled) __asm__("FUN_09268f00");
    int hasIPDStyles() __asm__("FUN_09268fa4");
    void load() __asm__("FUN_09269068");
    unsigned styleCount() const { return m_styleCount; }
    unsigned ruleStyleCount() const { return m_ruleStyleCount; }

private:
    CGMapPointContext *m_context;
    CGMapStyleStreet *m_styles;
    unsigned m_styleCount;
    CGMapStyleStreet *m_ipdStyles;
    unsigned m_ipdStyleCount;
    CGMapStyleStreet *m_ruleStyles;
    CGMapStyleStreet **m_stylesOfRule;
    unsigned m_ruleStyleCount;
    CGMapStyleStreetRules m_rules;
    CGMapStyleTrail *m_trails;
    unsigned m_trailCount;
    int m_hasIPDStyles;
};

#endif
