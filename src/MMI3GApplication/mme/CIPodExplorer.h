#ifndef CIPODEXPLORER_H
#define CIPODEXPLORER_H

#pragma interface

#include "CHBString.h"

class CIPodExplorer {
public:
    int closeSession(void *listener, const int &session) __asm__("FUN_084542ac");
    int enterSubfolder(void *listener, const int &session, int index, int count) __asm__("FUN_08454380");
    int requestEntries(void *listener, const int &session, int index, int count, const void *filter)
        __asm__("FUN_084543e4");
    const int &session() const { return m_session; }
    const int &entryCount() const { return m_entryCount; }
    const int &result() const { return m_result; }
    const int &contentType() const { return m_contentType; }
    const CHBString &path() const { return m_path; }
    const CHBString &name() const { return m_name; }

private:
    char m_0[0x80];
    int m_session;
    int m_entryCount;
    int m_result;
    int m_contentType;
    CHBString m_path;
    CHBString m_name;
};

#endif
