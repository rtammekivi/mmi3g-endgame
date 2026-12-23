#ifndef CHBTRACESCOPEMANAGER_H
#define CHBTRACESCOPEMANAGER_H

#pragma interface

struct CHBTraceScope {
    void setLevels(unsigned char text, unsigned char binary)
    {
        m_text = text;
        m_binary = binary;
    }
    void setLevels(unsigned char text, unsigned char binary, unsigned char mode)
    {
        m_text = text;
        m_binary = binary;
        m_mode = mode;
    }

    const char *m_name;
    unsigned char m_text;
    unsigned char m_binary;
    unsigned char m_mode;
};

class CHBTracePersistence;

class CHBTraceScopeList {
public:
    CHBTraceScope *&at(int index) __asm__("FUN_0804b394");
    CHBTraceScope *const &entry(int index) const __asm__("FUN_0804b664");
    CHBTraceScope *scope(unsigned index) __asm__("FUN_0805dda8");
    int setLevels(const char *name, unsigned char text, unsigned char binary) __asm__("FUN_0805d9f4");
    int setLevels(const char *name, unsigned char text, unsigned char binary, unsigned char mode) __asm__("FUN_0805dabc");
    void setBinaryLevel(unsigned first, unsigned last, unsigned char level) __asm__("FUN_0805ddd4");
    void setTextLevel(unsigned first, unsigned last, unsigned char level) __asm__("FUN_0805de18");
    int setScope(unsigned index, unsigned char text, unsigned char binary, unsigned char mode) __asm__("FUN_0805de5c");
    int load(const char *path) __asm__("FUN_0805db98");
    int load(CHBTracePersistence *persistence, const char *name) __asm__("FUN_0805dea8");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CHBTraceScope **m_data;
    CHBTraceScope *m_default;
    int m_saved;
    int m_enabled;
};

class CHBTraceScopeIndex {
public:
    CHBTraceScopeIndex(const CHBTraceScopeList *scopes);
    ~CHBTraceScopeIndex();
    int find(const char *name) __asm__("FUN_0805fa58");
    void sort(int first) __asm__("FUN_0805fce0");
    int matches(int index, const char *name) __asm__("FUN_0805f98c");

    int count() const { return m_count; }
    CHBTraceScope *&at(int index) { return m_scopes[index]; }

    CHBTraceScope **m_scopes;
    int m_count;
};

CHBTraceScopeIndex *hbTraceScopeIndex(const CHBTraceScopeList *scopes) __asm__("FUN_0805d65c");

#endif
