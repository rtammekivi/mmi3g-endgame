#ifndef GIRCLOGS_H
#define GIRCLOGS_H

#include "CHBString.h"

class CHBMutex {
public:
    CHBMutex(int recursive, int shared);
    ~CHBMutex();
    void lock() __asm__("FUN_08043018");
    void unlock() __asm__("FUN_08043030");

private:
    int m_sync[2];
};

class CGIrcStream {
public:
    int write(const CHBString &s) __asm__("FUN_08045f24");
    int read(CHBString &s) __asm__("FUN_08045fe0");
};

class CGIrcLogEntry {
public:
    CGIrcLogEntry() {}
    virtual int read(CGIrcStream &s);
    virtual int write(CGIrcStream &s);
    CGIrcLogEntry &operator=(const CGIrcLogEntry &e);
    virtual ~CGIrcLogEntry();
};

class CGIrcLogBase;

class CGIrcLogListener {
public:
    CGIrcLogListener();
    virtual void logged(CGIrcLogBase *log, CGIrcLogEntry *e) = 0;
    virtual ~CGIrcLogListener();
};

class CGIrcLogListenerList {
public:
    CGIrcLogListenerList();
    int count() const { return m_count; }
    void *&operator[](int index) __asm__("FUN_08061ea0");
    void append(void *const &listener) __asm__("FUN_08062044");
    void remove(int first, int last) __asm__("FUN_08061e00");
    int indexOf(void *const &listener) const __asm__("FUN_08061ca8");

private:
    int m_count;
    int m_capacity;
    void **m_data;
    void *m_default;
};

class CGIrcLogBase {
public:
    CGIrcLogBase(unsigned short type, int id, unsigned char flags);
    virtual int decode(const unsigned char *data, int length) = 0;
    virtual int read(CGIrcStream &s) = 0;
    virtual int write(CGIrcStream &s) = 0;
    virtual void reset() = 0;
    virtual const CHBString &name() = 0;
    virtual CHBString fileName(int index) = 0;
    virtual int changed() = 0;
    virtual void clearChanged() = 0;
    virtual bool isEmpty() = 0;
    virtual void summary() = 0;
    virtual ~CGIrcLogBase();
    void notify(const CGIrcLogEntry *e) __asm__("FUN_08061ed4");
    int hasListener(CGIrcLogListener *listener) const __asm__("FUN_08061cd8");
    void addListener(CGIrcLogListener *listener) __asm__("FUN_08062060");
    void removeListener(CGIrcLogListener *listener) __asm__("FUN_08061e60");
    int store(int index) __asm__("FUN_08061b60");
    unsigned short type() const { return m_type; }
    int id() const { return m_id; }
    const unsigned char &lastFile() const { return m_flags; }

private:
    CGIrcLogListenerList m_listeners;
    unsigned short m_type;
    int m_id;
    unsigned char m_flags;
};

extern int ircTraceLevel __asm__("d_08074d44");
extern CHBString ircFileNameFormat __asm__("d_080761fc");
void ircTrace(const char *fmt, ...) __asm__("FUN_08067750");
void ircError(const char *fmt, ...) __asm__("FUN_080676bc");
void hbAssertFailed(int line, const char *file) __asm__("FUN_0806bc78");
extern const char msgBufferTooSmall[] __asm__("s_080709cc");
extern const char fileNameSuffix[] __asm__("s_080709f0");
extern const char msgBufferCreated[] __asm__("s_080709f4");
extern const char msgSummary[] __asm__("s_080718a4");
extern const char textAllowed[] __asm__("s_08071894");
extern const char textIgnored[] __asm__("s_0807189c");
extern const char textIrcFile[] __asm__("s_0807180c");
extern const char textIrcVersion[] __asm__("s_0807188c");
extern const char textIrcVersion2[] __asm__("s_08071818");
extern const char textIrcVersion3[] __asm__("s_08071820");
extern const char textIrcVersion4[] __asm__("s_08071828");
extern const char msgWrongType[] __asm__("s_08071830");
extern const char msgWrongSignature[] __asm__("s_0807185c");
extern int ircFileVersion2 __asm__("d_080761e0");
extern int ircFileVersion3 __asm__("d_080761dc");
extern int ircFileVersion4 __asm__("d_080761d8");

template <class T> class CGIrcRingBuffer {
public:
    CGIrcRingBuffer(const CHBString &name, int size, const CHBString &fileName, const CHBString &fileNameFormat);
    ~CGIrcRingBuffer();
    void reset();
    CHBString fileName(int index) const;
    void summary();
    void lock();
    void unlock();
    T *next(T *e);
    T *previous(T *e);
    int add(const T *e);
    int changed() const { return m_changed; }
    void clearChanged() { m_changed = 0; }
    bool isEmpty() const { return m_free == m_capacity; }

    CHBString m_name;
    CHBString m_fileName;
    CHBString m_fileNameFormat;
    int m_capacity;
    T *m_entries;
    int m_first;
    int m_free;
    int m_overflows;
    int m_allowOverflow;
    CHBMutex m_mutex;
    int m_changed;
};

template <class T>
CGIrcRingBuffer<T>::CGIrcRingBuffer(const CHBString &name, int size, const CHBString &fileName,
                                    const CHBString &fileNameFormat)
    : m_name(name), m_fileName(fileName), m_fileNameFormat(fileNameFormat), m_entries(0), m_first(0),
      m_overflows(0), m_allowOverflow(1), m_mutex(1, 0), m_changed(0)
{
    if (size <= 0) {
        if (ircTraceLevel > 1)
            ircTrace(msgBufferTooSmall, size, name.c_str());
        size = 1;
    }
    m_capacity = size;
    m_free = size;
    if (m_fileNameFormat.isEmpty()) {
        m_fileNameFormat = m_fileName;
        m_fileNameFormat.append(fileNameSuffix);
    }
    if (ircTraceLevel > 3)
        ircTrace(msgBufferCreated, m_name.c_str(), m_capacity);
    m_entries = new T[m_capacity];
    if (!m_entries)
        hbAssertFailed(185, ircSourceFile);
}

template <class T> CGIrcRingBuffer<T>::~CGIrcRingBuffer()
{
}

template <class T> void CGIrcRingBuffer<T>::reset()
{
    m_mutex.lock();
    if (m_free != m_capacity) {
        m_free = m_capacity;
        m_first = 0;
        m_changed = 1;
    }
    m_mutex.unlock();
}

template <class T> CHBString CGIrcRingBuffer<T>::fileName(int index) const
{
    if (index == 0)
        return m_fileName;
    CHBString s;
    s.format(m_fileNameFormat.c_str(), index);
    return s;
}

template <class T> void CGIrcRingBuffer<T>::summary()
{
    if (ircTraceLevel > 3)
        ircTrace(msgSummary, m_name.c_str(), m_capacity * sizeof(T), m_capacity, m_capacity - m_free, m_free,
                 m_allowOverflow ? textAllowed : textIgnored, m_overflows);
}

template <class T> void CGIrcRingBuffer<T>::lock()
{
    m_mutex.lock();
}

template <class T> void CGIrcRingBuffer<T>::unlock()
{
    m_mutex.unlock();
}

template <class T> T *CGIrcRingBuffer<T>::next(T *e)
{
    m_mutex.lock();
    int i = -1;
    if (m_capacity > m_free) {
        if (e == 0) {
            i = m_first + m_free;
            if (i >= m_capacity)
                i -= m_capacity;
        } else {
            i = e - m_entries;
            if (i >= 0 && i < m_capacity) {
                i++;
                if (i >= m_capacity)
                    i -= m_capacity;
                if (i == m_first)
                    i = -1;
            } else
                i = -1;
        }
    }
    if (i >= 0)
        e = &m_entries[i];
    else
        e = 0;
    m_mutex.unlock();
    return e;
}

template <class T> T *CGIrcRingBuffer<T>::previous(T *e)
{
    m_mutex.lock();
    int i = -1;
    if (m_capacity > m_free) {
        if (e == 0) {
            i = m_first - 1;
            if (i < 0)
                i += m_capacity;
        } else {
            i = e - m_entries;
            if (i >= 0 && i < m_capacity) {
                i--;
                if (i < 0)
                    i += m_capacity;
                if (i == m_first + m_free - 1)
                    i = -1;
            } else
                i = -1;
        }
    }
    if (i >= 0)
        e = &m_entries[i];
    else
        e = 0;
    m_mutex.unlock();
    return e;
}

template <class T> int CGIrcRingBuffer<T>::add(const T *e)
{
    int ok = 0;
    if (!e)
        hbAssertFailed(305, ircSourceFile);
    else {
        m_mutex.lock();
        if (m_allowOverflow || m_free > 0) {
            int i = m_first;
            if (++m_first >= m_capacity)
                m_first = 0;
            if (m_free > 0)
                m_free--;
            else
                m_overflows++;
            m_entries[i] = *e;
            m_changed = 1;
            ok = 1;
        } else
            m_overflows++;
        m_mutex.unlock();
    }
    return ok;
}

template <class T> class CGIrcLog : public CGIrcLogBase {
public:
    CGIrcLog(unsigned short type, const CHBString &name, int size, const CHBString &fileName, unsigned char flags);
    int decode(const unsigned char *data, int length);
    int read(CGIrcStream &s);
    int write(CGIrcStream &s);
    void reset();
    const CHBString &name();
    CHBString fileName(int index);
    int changed();
    void clearChanged();
    bool isEmpty();
    void summary();
    int add(const T &e);

    CGIrcRingBuffer<T> m_buffer;
};

template <class T>
CGIrcLog<T>::CGIrcLog(unsigned short type, const CHBString &name, int size, const CHBString &fileName, unsigned char flags)
    : CGIrcLogBase(type, T::s_logId, flags), m_buffer(name, size, fileName, ircFileNameFormat)
{
}

template <class T> int CGIrcLog<T>::write(CGIrcStream &s)
{
    T *e = 0;
    int n = 0;
    n = s.write(CHBString(textIrcFile));
    n += s.write(CHBString(textIrcVersion));
    n += s.write(name());
    m_buffer.lock();
    while ((e = m_buffer.next(e)) != 0) {
        int k = e->write(s);
        if (k <= 0)
            break;
        n += k;
    }
    m_buffer.unlock();
    return n;
}

template <class T> int CGIrcLog<T>::read(CGIrcStream &s)
{
    T e;
    CHBString signature;
    int n = s.read(signature);
    if (signature == CHBString(textIrcFile)) {
        CHBString version;
        n += s.read(version);
        if (version == CHBString(textIrcVersion2))
            ircFileVersion2 = 1;
        else
            ircFileVersion2 = 0;
        int v3 = version == CHBString(textIrcVersion3) || version == CHBString(textIrcVersion2);
        if (v3)
            ircFileVersion3 = 1;
        else
            ircFileVersion3 = 0;
        int v4 = version == CHBString(textIrcVersion4) || version == CHBString(textIrcVersion3) ||
                 version == CHBString(textIrcVersion2);
        if (v4)
            ircFileVersion4 = 1;
        else
            ircFileVersion4 = 0;
        CHBString type;
        n += s.read(type);
        if (name() == type) {
            m_buffer.lock();
            for (;;) {
                int k = e.read(s);
                if (k <= 0)
                    break;
                n += k;
                m_buffer.add(&e);
            }
            m_buffer.unlock();
        } else if (ircTraceLevel > 0)
            ircError(msgWrongType, name().c_str(), type.c_str());
    } else if (ircTraceLevel > 0)
        ircError(msgWrongSignature, name().c_str(), signature.c_str());
    return n;
}

template <class T> int CGIrcLog<T>::add(const T &e)
{
    int ok = m_buffer.add(&e);
    if (ok)
        notify(&e);
    return ok;
}

template <class T> void CGIrcLog<T>::reset()
{
    m_buffer.reset();
}

template <class T> const CHBString &CGIrcLog<T>::name()
{
    return m_buffer.m_name;
}

template <class T> CHBString CGIrcLog<T>::fileName(int index)
{
    return m_buffer.fileName(index);
}

template <class T> int CGIrcLog<T>::changed()
{
    return m_buffer.changed();
}

template <class T> void CGIrcLog<T>::clearChanged()
{
    m_buffer.clearChanged();
}

template <class T> bool CGIrcLog<T>::isEmpty()
{
    return m_buffer.isEmpty();
}

template <class T> void CGIrcLog<T>::summary()
{
    m_buffer.summary();
}

#endif
