#ifndef CGNAVDEVCOMMANDS_H
#define CGNAVDEVCOMMANDS_H

#pragma interface
#include "CGNavDevLogDev.h"
#include "CHBList.h"

class CGNavDevCommand;

class CGNavDevContext {
public:
    virtual void unused0();
    CGNavDevLogDev *logDev() __asm__("FUN_08d6889c");
    int notify(int functionId, int isOn) __asm__("FUN_08d68860");
};

class CGNavDevMessage {
public:
    unsigned short handle() const { return m_handle; }
    unsigned short functionId() const { return m_functionId; }

private:
    char m_pad0[26];
    unsigned short m_functionId;
    char m_pad28[8];
    int m_handle;
};

class CGNavDevCommandListener {
public:
    virtual void commandFinished(CGNavDevCommand *command);
    virtual void commandStarted(CGNavDevCommand *command);
};

class CGNavDevCommand {
public:
    CGNavDevCommand(CGNavDevCommandListener *listener = 0) : m_context(0), m_listener(listener) {}
    virtual void run(CGNavDevContext *context) = 0;
    virtual bool processResult(const CGNavDevMessage &message) = 0;
    virtual bool processError(const CGNavDevMessage &message) = 0;
    virtual int handle() const = 0;
    virtual void setHandle(int handle) = 0;
    virtual void abort() = 0;
    virtual CHBString toString() const = 0;
    virtual ~CGNavDevCommand();

protected:
    CGNavDevContext *m_context;
    CGNavDevCommandListener *m_listener;
};

class CLISelectionCriterion {
public:
    CLISelectionCriterion(const CLISelectionCriterion &other) : m_type(other.m_type), m_dataType(other.m_dataType), m_sort(other.m_sort) {}
    virtual ~CLISelectionCriterion();

    int m_type;
    int m_dataType;
    int m_sort;
};

class CLISelectionCriterionList {
public:
    const CLISelectionCriterion &operator[](int index) const __asm__("FUN_08da2fa8");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[6];
};

class CLISelectionCriteria {
public:
    CLISelectionCriteria(int capacity);
    ~CLISelectionCriteria();

    int m_0;
    CLISelectionCriterionList m_criteria;
};

class CGNavDevSelectionCriteriaGetCommand : public CGNavDevCommand {
public:
    virtual void run(CGNavDevContext *context) __asm__("FUN_08da2c8c");
    virtual bool processResult(const CGNavDevMessage &message) __asm__("FUN_08da3088");
    virtual bool processError(const CGNavDevMessage &message) __asm__("FUN_08da2fe0");
    virtual int handle() const;
    virtual void setHandle(int handle);
    virtual void abort();
    virtual CHBString toString() const __asm__("FUN_08da2e3c");
    virtual ~CGNavDevSelectionCriteriaGetCommand();
    virtual void setLocation(const CNavLocation &location);
    virtual const CHBList<unsigned int> &criteria() const;
    virtual void notifySuccess();
    virtual void notifyError();

private:
    CNavLocation m_location;
    int m_requestHandle;
    CHBList<unsigned int> m_criteria;
    int m_handle;
};

struct SNavValueCount {
    int m_count;
    int m_hasMore;
};

class CGNavDevValueCountGetCommand : public CGNavDevCommand {
public:
    CGNavDevValueCountGetCommand();
    CGNavDevValueCountGetCommand(CGNavDevCommandListener *listener);
    virtual void run(CGNavDevContext *context) __asm__("FUN_08da32dc");
    virtual bool processResult(const CGNavDevMessage &message) __asm__("FUN_08da33d0");
    virtual bool processError(const CGNavDevMessage &message);
    virtual int handle() const;
    virtual void setHandle(int handle);
    virtual void abort();
    virtual CHBString toString() const __asm__("FUN_08da35e4");
    virtual ~CGNavDevValueCountGetCommand();
    virtual void setLocation(const CNavLocation &location);
    virtual const int &count() const;
    virtual void notifySuccess();
    virtual void notifyError();

private:
    CNavLocation m_location;
    int m_requestHandle;
    SNavValueCount m_count;
    int m_handle;
    int m_isLocationSet;
};

class CGNavDevValueSpellGetCommand : public CGNavDevCommand {
public:
    virtual void run(CGNavDevContext *context) __asm__("FUN_08da3848");
    virtual bool processResult(const CGNavDevMessage &message) __asm__("FUN_08da3928");
    virtual bool processError(const CGNavDevMessage &message);
    virtual int handle() const;
    virtual void setHandle(int handle);
    virtual void abort();
    virtual CHBString toString() const __asm__("FUN_08da3b4c");
    virtual ~CGNavDevValueSpellGetCommand();
    virtual void setLocation(const CNavLocation &location);
    virtual const CHBString &unique() const;
    virtual void notifySuccess();
    virtual void notifyError();

private:
    CNavLocation m_location;
    int m_requestHandle;
    CHBString m_unique;
    CHBString m_valid;
    int m_isFullMatch;
    int m_handle;
};

class CNavValueTable {
private:
    int m_data[4];
};

class CNavValueSpeakables {
private:
    int m_data[4];
};

class CGNavDevValueListGetCommand : public CGNavDevCommand {
public:
    virtual void run(CGNavDevContext *context) __asm__("FUN_08da3dc4");
    virtual bool processResult(const CGNavDevMessage &message) __asm__("FUN_08da3ee4");
    virtual bool processError(const CGNavDevMessage &message);
    virtual int handle() const;
    virtual void setHandle(int handle);
    virtual void abort();
    virtual CHBString toString() const __asm__("FUN_08da410c");
    virtual ~CGNavDevValueListGetCommand();
    virtual void setLocation(const CNavLocation &location);
    virtual const CNavValueTable &values() const;
    virtual void setListener(CGNavDevCommandListener *listener);
    virtual void notifySuccess();
    virtual void notifyError();

private:
    CNavLocation m_location;
    unsigned char m_getOption;
    int m_sortOption;
    unsigned int m_limit;
    int m_requestHandle;
    unsigned char m_resultOption;
    int m_dataType;
    CNavValueTable m_values;
    CNavValueSpeakables m_speakables;
    int m_handle;
};

class CGNavDevTransformGetCommand : public CGNavDevCommand {
public:
    virtual void run(CGNavDevContext *context) __asm__("FUN_08da43a4");
    virtual bool processResult(const CGNavDevMessage &message) __asm__("FUN_08da448c");
    virtual bool processError(const CGNavDevMessage &message);
    virtual int handle() const;
    virtual void setHandle(int handle);
    virtual void abort();
    virtual CHBString toString() const __asm__("FUN_08da46d8");
    virtual ~CGNavDevTransformGetCommand();
    virtual void setLocation(const CNavLocation &location);
    virtual CNavLocation result() const;
    virtual void notifySuccess();
    virtual void notifyError();

private:
    CNavLocation m_location;
    CNavLocation m_result;
    int m_handle;
};

class CNavSpeakableLocation {
public:
    CNavSpeakableLocation &operator=(const CNavSpeakableLocation &other) __asm__("FUN_08341458");
    CHBString toString() const __asm__("FUN_083411ac");

private:
    int m_data[6];
};

CNavSpeakableLocation &toSpeakable(CNavSpeakableLocation &speakable, const CNavSelectionCriteria &criteria) __asm__("FUN_08d8b138");

class CGNavDevVicinityDescriptionCommand : public CGNavDevCommand {
public:
    virtual void run(CGNavDevContext *context) __asm__("FUN_08da2520");
    virtual bool processResult(const CGNavDevMessage &message) __asm__("FUN_08da2620");
    virtual bool processError(const CGNavDevMessage &message);
    virtual int handle() const;
    virtual void setHandle(int handle);
    virtual void abort();
    virtual CHBString toString() const;
    virtual ~CGNavDevVicinityDescriptionCommand();
    virtual void setLocation(const CNavLocation &location);
    virtual void unused10();
    virtual void unused11();
    virtual void notifySuccess();
    virtual void notifyError();

private:
    CNavLocation m_location;
    unsigned short m_flags;
    CNavLocation m_current;
    CNavLocation m_previous;
    CNavLocation m_next;
    CNavSpeakableLocation m_currentSpeakable;
    CNavSpeakableLocation m_previousSpeakable;
    CNavSpeakableLocation m_nextSpeakable;
    int m_handle;
};

#endif
