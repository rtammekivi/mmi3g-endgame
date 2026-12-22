#ifndef CGMMERIPREQUEST_H
#define CGMMERIPREQUEST_H

#pragma interface

#include "CHBString.h"

enum ERipRequestType {
    RIPREQUESTTYPE_NONE,
    RIPREQUESTTYPE_SET_DEST_BY_ID,
    RIPREQUESTTYPE_SET_DEST_BY_NAME,
    RIPREQUESTTYPE_SET_ENCODE_FORMAT,
    RIPREQUESTTYPE_RIP_SINGLE,
    RIPREQUESTTYPE_RIP_MULTIPLE,
    RIPREQUESTTYPE_ABORT_SINGLE,
    RIPREQUESTTYPE_ABORT_MULTIPLE,
    RIPREQUESTTYPE_ABORT_ALL,
    RIPREQUESTTYPE_SUSPEND_RIP,
    RIPREQUESTTYPE_RESUME_RIP,
    RIPREQUESTTYPE_SET_RIPMODE,
    RIPREQUESTTYPE_MOVE_FILE,
    RIPREQUESTTYPE_DELETE_FILE,
    RIPREQUESTTYPE_DELETE_MULTIPLE_FILES,
    RIPREQUESTTYPE_DELETE_FOLDER,
    RIPREQUESTTYPE_SET_TEMPLATE,
    RIPREQUESTTYPE_SET_METADATA
};

class CGMmeRipRequest {
public:
    CGMmeRipRequest(int type, const CHBString &name, unsigned long long id, unsigned long long option);
    CGMmeRipRequest(unsigned long long folderId, int folderMode);
    CGMmeRipRequest(int type, const CHBString &name, const CHBString &value, unsigned long long id,
                    unsigned long long option);
    CGMmeRipRequest(const CHBString &filename, unsigned long long fileId, int startMode);
    CGMmeRipRequest(const CHBString &files, int startMode);
    CGMmeRipRequest(int type, const CHBString &name, int mode, unsigned long long id, unsigned long long option);
    CGMmeRipRequest(int ripMode);
    CGMmeRipRequest(unsigned long long folderId, int recursiveMode, int deleteMode);
    void *operator new(unsigned size) throw();
    virtual ~CGMmeRipRequest();
    const char *typeName() const __asm__("FUN_083e842c");
    int type() const { return m_type; }
    unsigned long long id() const { return m_id; }
    int ripMode() const { return m_ripMode; }
    int startMode() const { return m_startMode; }
    const CHBString &name() const { return m_name; }
    const CHBString &value() const { return m_value; }
    int mode() const { return m_mode; }

    int m_type;
    union {
        unsigned long long m_id;
        int m_ripMode;
    };
    union {
        unsigned long long m_option;
        int m_startMode;
    };
    CHBString m_name;
    CHBString m_value;
    int m_mode;
    CGMmeRipRequest *m_next;
};

#endif
