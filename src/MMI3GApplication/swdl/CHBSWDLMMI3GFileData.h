#ifndef CHBSWDLMMI3GFILEDATA_H
#define CHBSWDLMMI3GFILEDATA_H

#include "CHBSWDLDataObject.h"

#pragma interface

struct FILE;

class CHBSWDLMMI3GFileData : public CHBSWDLDataObject {
public:
    CHBSWDLMMI3GFileData(const CHBString &root, const CHBString &directory, const CHBString &subdirectory,
        const CHBString &fileName, int id, const CHBString &version);
    virtual ~CHBSWDLMMI3GFileData();
    void operator delete(void *object) __asm__("FUN_0807e414");
    virtual int readData(char *buffer, unsigned size) __asm__("FUN_08f9d5dc");
    virtual CHBString path();

private:
    int openSource() __asm__("FUN_08f9d414");
    int closeSource() __asm__("FUN_08f9d6a0");

    int m_4;
    CHBString m_root;
    CHBString m_directory;
    CHBString m_subdirectory;
    CHBString m_fileName;
    CHBString m_path;
    int m_position;
    int m_length;
    FILE *m_source;
    int m_id;
    CHBString m_version;
};

#endif
