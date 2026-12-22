#ifndef CASWDLMETAINFOREADER_H
#define CASWDLMETAINFOREADER_H

#include "CSwdlFileLineList.h"

class CASWDLMetaInfoListener {
public:
    CASWDLMetaInfoListener();
    virtual ~CASWDLMetaInfoListener();
    virtual void v2();
    virtual void v3();
};

class CASWDLMetaInfoReader {
public:
    CASWDLMetaInfoReader(CASWDLMetaInfoListener *listener, int);
    ~CASWDLMetaInfoReader();
    void setPath(const CSwdlString &path) __asm__("FUN_086a584c");
    int import(const CSwdlStringList &lines) __asm__("FUN_086a77a4");
    unsigned userSwdl() const __asm__("FUN_086a5ab0");
    int userSwdlId() const __asm__("FUN_086a5ac4");
    unsigned userSwdlMedium() const __asm__("FUN_086a5af0");
    void countAttempt() __asm__("FUN_086a5ad8");
    int target() const __asm__("FUN_086a5950");
    void setMode(int mode) __asm__("FUN_086a5978");
    void start(const CSwdlString &path, int phase) __asm__("FUN_086a86b0");
    void setServer(const CHBString &server) __asm__("FUN_086a8c08");
    int exportTo(CSwdlFileLineList &lines, int, int, int) __asm__("FUN_086a8c94");
    void cancel() __asm__("FUN_086a8c60");
    int isRebootNecessary() __asm__("FUN_086a5b04");
    void parse() __asm__("FUN_086a580c");
    void close() __asm__("FUN_086a5962");
    CHBString targetPath(const int &target, const CHBString &source) __asm__("FUN_086a7220");
    void setSource(int source) { m_source = source; }

    const CSwdlString &path() const { return m_path; }

private:
    int m_0[22];
    CSwdlString m_path;
    int m_64[13];
    int m_source;
    int m_9c;
};

#endif
