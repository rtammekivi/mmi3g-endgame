#ifndef CSISADAPTOR_H
#define CSISADAPTOR_H

#pragma interface

class CSisNotification {
public:
    CSisNotification();
    CSisNotification &operator=(const CSisNotification &notification) __asm__("FUN_08ea1f9c");

    int isActive() const __asm__("FUN_08ea1d54");
    int id() const __asm__("FUN_08ea1d6a");
    void *buffer() const __asm__("FUN_08ea1d7a");
    int size() const __asm__("FUN_08ea1d8a");
    void notify(const void *data, int size) const __asm__("FUN_08ea1d9a");
    int isSingle() const __asm__("FUN_08ea1db2");

private:
    int m_id;
    void *m_buffer;
    int m_size;
    int m_isPersistent;
    void (*m_callback)(void *context, const void *data, int size);
    void *m_context;
};

class CSISAdaptor {
public:
    enum { MAX_NOTIFICATIONS = 32 };
    enum EError { ERROR_INSTANCE = 1, ERROR_CONNECTION, ERROR_COMMAND, ERROR_RECEIVE, ERROR_LENGTH };

    static CSisNotification *notification(unsigned int index) __asm__("FUN_08ea1f38");
    static void clearNotifications() __asm__("FUN_08ea1fc8");
    static int initialize() __asm__("FUN_08ea2024");
    static void closeOnError(int error) __asm__("FUN_08ea232c");
    static int checkNotifyRequest() __asm__("FUN_08ea2374");
    static int write(int id, float value) __asm__("FUN_08ea25e0");
    static int write(int id, int value) __asm__("FUN_08ea26c4");
    static int write8(int id, unsigned char value) __asm__("FUN_08ea27a4");
    static int write(int id, const void *data, int size) __asm__("FUN_08ea2890");
    static int read(int id, void *data, unsigned int *size) __asm__("FUN_08ea2984");
    static void writeAll(int value) __asm__("FUN_08ea2ac8");
};

int getNavPortId(unsigned int port) __asm__("FUN_08ea1dc4");

#endif
