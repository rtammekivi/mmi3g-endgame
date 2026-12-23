#ifndef CGGRDRAWCONTEXT_H
#define CGGRDRAWCONTEXT_H

#pragma interface

#include "CGGRTransform.h"

class CGGRDisplayList;

class CGGRMutex {
public:
    void lock() __asm__("FUN_08d0f5f0");
    void unlock() __asm__("FUN_08d0f6b0");
};

struct SGGRDevice {
    int m_0[2];
    CGGRMutex m_mutex;
};

class CGGRDirection {
public:
    CGGRDirection(int value) : m_value(value) {}
    ~CGGRDirection() {}
    float value() const { return m_value; }

private:
    float m_value;
};

class CGGRGraphics {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void disable(unsigned capability);
    virtual void disableClient(unsigned array);
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void unused15();
    virtual void unused16();
    virtual void loadMatrix(const CGGRTransform &transform);
    virtual void unused18();
    virtual void unused19();
    virtual void unused20();
    virtual void pushMatrix();
    virtual void unused22();
    virtual void unused23();
    virtual void unused24();
    virtual void unused25();
    virtual void unused26();
    virtual void unused27();
    virtual void unused28();
    virtual void unused29();
    virtual void unused30();
    virtual void unused31();
    virtual void unused32();
    virtual void unused33();
    virtual void bindBuffer(int buffer);
    virtual void nextRanges(int &firstVertex, int &vertexCount, int &firstIndex, int &indexCount, int size);
    virtual void unused36();
    virtual void unused37();
    virtual void unused38();
    virtual void unused39();
    virtual void unused40();
    virtual void setAlpha(float alpha);
    virtual void beginList(CGGRDisplayList *list);
    virtual void setRepeated(int isRepeated);

    int m_4[2];
    int m_flags;
};

struct SGGRDrawContext {
    CGGRGraphics *graphics() const { return m_graphics; }

    SGGRDevice *m_device;
    const int *m_isStopped;
    const CGGRTransform *m_view;
    const CGGRTransform *m_screen;
    int m_16;
    CGGRTransform m_transform;
    CGGRTransform m_screenTransform;
    int m_116;
    int m_isSmooth;
    int m_isBlended;
    signed char m_textureKind;
    CGGRScale m_scaleX;
    CGGRScale m_scaleY;
    int m_140[2];
    CGGRDirection m_direction;
    float m_scale;
    CGGRGraphics *m_graphics;
    unsigned m_flags;
    int m_isRounded;
    int m_level;
    int m_scaledLevel;
    int m_176[15];
    int m_width;
    unsigned m_color;
    unsigned m_borderColor;
    CGGRTransform m_modelView;
    int m_296;
    int m_changes;
    int m_pass;
    int m_308;
    int m_features;
};

#endif
