#ifndef CASWDLLOGPOSTMISSINGREADER_H
#define CASWDLLOGPOSTMISSINGREADER_H

#pragma interface

#include "CSWString.h"

class CASWDLLogPostMissingReader {
public:
    CASWDLLogPostMissingReader();
    virtual ~CASWDLLogPostMissingReader();

private:
    void read(const CSWString &path) __asm__("FUN_08698e4c");

    CSWString m_path;
    CSWString m_16;
    CSWString m_text;
    CSWString m_user;
};

#endif
