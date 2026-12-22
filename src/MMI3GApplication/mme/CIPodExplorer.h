#ifndef CIPODEXPLORER_H
#define CIPODEXPLORER_H

#pragma interface

#include "CHBString.h"
#include "CMetadataValueList.h"

struct SExplorerEntry {
    const int &type() const { return m_type; }

    int m_index;
    int m_type;
    CHBString m_name;
    CMetadataValueList m_values;
};

class CExplorerEntryList {
public:
    const SExplorerEntry &operator[](int i) const __asm__("FUN_083f28d0");
    int count() const { return m_count; }

private:
    int m_count;
};

class CIPodExplorer {
public:
    int startSession(void *listener, const long long &mediumID, const CHBString &path, int count)
        __asm__("FUN_0845422c");
    int enterFolder(void *listener, const int &session, const CHBString &path, int count) __asm__("FUN_08454304");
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
    const CExplorerEntryList &entries() const { return m_entries; }

private:
    char m_0[0x80];
    int m_session;
    int m_entryCount;
    int m_result;
    int m_contentType;
    CHBString m_path;
    CHBString m_name;
    CExplorerEntryList m_entries;
};

#endif
