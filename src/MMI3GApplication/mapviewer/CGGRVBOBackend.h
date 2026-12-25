#ifndef CGGRVBOBACKEND_H
#define CGGRVBOBACKEND_H

#pragma interface

#include "CGVertexBufferManager.h"

class CGGRBlock {
public:
    CGGRBlock(unsigned size);
    ~CGGRBlock() { operator delete(m_data); }
    unsigned capacity() const { return m_data ? *m_data : 0; }
    char *data() const { return m_data ? (char *)(m_data + 1) : 0; }
    void swap(CGGRBlock &other)
    {
        unsigned *data = m_data;
        m_data = other.m_data;
        other.m_data = data;
    }

private:
    unsigned *m_data;
};

class CGGRBackend {
public:
    virtual ~CGGRBackend();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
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
    virtual void unused17();
    virtual void unused18();
    virtual void unused19();
    virtual void unused20();
    virtual void unused21();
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
    virtual void bind(int buffer);
    virtual void nextRanges(int &firstVertex, int &vertexCount, int &firstIndex, int &indexCount, int size) __asm__("FUN_092eea3c");

private:
    int m_4[4];
};

class CGGRVBOBackend : public CGGRBackend {
public:
    CGGRVBOBackend(CGVertexBufferManager *manager);
    virtual ~CGGRVBOBackend();
    virtual void nextRanges(int &firstVertex, int &vertexCount, int &firstIndex, int &indexCount, int size) __asm__("FUN_092eea3c");

    void enableClientState(int array) __asm__("FUN_092ee874");
    void disableClientState(int array) __asm__("FUN_092ee8c0");
    int upload() __asm__("FUN_092eeaa0");
    void setTexturePointer(int components, int type, int stride, const void *data) __asm__("FUN_092eebac");
    void setVertexPointer(int components, int type, int stride, const void *data) __asm__("FUN_092eec38");
    void drawElements(int mode, int count, int type, const unsigned short *indices) __asm__("FUN_092eed5c");
    void drawArrays(int mode, int first, int count) __asm__("FUN_092eefc8");
    void reserve(CGGRBlock &block, unsigned used, unsigned size) __asm__("FUN_092eecb4");
    int sizeOf(int type) __asm__("FUN_092eeb64");

private:
    CGGRBlock m_vertices;
    int m_vertexSize;
    CGGRBlock m_textures;
    int m_textureSize;
    int m_vertexType;
    int m_vertexTypeSize;
    int m_vertexStride;
    const void *m_vertexData;
    int m_textureComponents;
    int m_textureType;
    int m_textureTypeSize;
    int m_textureStride;
    const void *m_textureData;
    int m_isImmediate;
    int m_isTextured;
    CGVertexBufferManager *m_manager;
    int m_vertexStart;
    int m_textureStart;
};

#endif
