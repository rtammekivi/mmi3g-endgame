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
    CHBTraceScope *&at(int index) __asm__("FUN_0805f3e4");
    CHBTraceScope *const &entry(int index) const __asm__("FUN_0807193c");
    CHBTraceScope *scope(unsigned index) __asm__("FUN_08095694");
    int setLevels(const char *name, unsigned char text, unsigned char binary) __asm__("FUN_080952e0");
    int setLevels(const char *name, unsigned char text, unsigned char binary, unsigned char mode) __asm__("FUN_080953a8");
    void setBinaryLevel(unsigned first, unsigned last, unsigned char level) __asm__("FUN_080956c0");
    void setTextLevel(unsigned first, unsigned last, unsigned char level) __asm__("FUN_08095704");
    int setScope(unsigned index, unsigned char text, unsigned char binary, unsigned char mode) __asm__("FUN_08095748");
    int load(const char *path) __asm__("FUN_08095484");
    int load(CHBTracePersistence *persistence, const char *name) __asm__("FUN_08095794");
    int save(CHBTracePersistence *persistence, const char *name) __asm__("FUN_0809521c");
    int count() const { return m_count; }
    unsigned char isEnabled() const
    {
        if (m_enabled)
            return 1;
        return 0;
    }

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
    int find(const char *name) __asm__("FUN_0809b0c4");
    void sort(int first) __asm__("FUN_0809b34c");
    int matches(int index, const char *name) __asm__("FUN_0809aff8");

    int count() const { return m_count; }
    CHBTraceScope *&at(int index) { return m_scopes[index]; }

    CHBTraceScope **m_scopes;
    int m_count;
};

CHBTraceScopeIndex *hbTraceScopeIndex(const CHBTraceScopeList *scopes) __asm__("FUN_08094f48");

#endif
