#ifndef COBJECTPOOL_H
#define COBJECTPOOL_H

class CSemaphore {
public:
    int lock() __asm__("FUN_081fd0fc");
    int unlock() __asm__("FUN_081fd138");

private:
    int m_0[5];
};

template <class T, int N>
class CObjectPool {
public:
    T *acquire();
    int release(T *object);

private:
    struct SSlot {
        T m_object;
        int m_isUsed;
    };

    SSlot m_slots[N];
    CSemaphore m_semaphore;
};

template <class T, int N>
T *CObjectPool<T, N>::acquire()
{
    T *object = 0;
    int result = m_semaphore.lock();
    int i = 0;
    if (result == 1) {
        for (; i < N; ++i) {
            if (!m_slots[i].m_isUsed) {
                m_slots[i].m_isUsed = 1;
                object = &m_slots[i].m_object;
                break;
            }
        }
        m_semaphore.unlock();
    }
    return object;
}

template <class T, int N>
int CObjectPool<T, N>::release(T *object)
{
    if (m_semaphore.lock() == 1) {
        for (int i = 0; i < N; ++i) {
            if (m_slots[i].m_isUsed && object == &m_slots[i].m_object) {
                m_slots[i].m_isUsed = 0;
                break;
            }
        }
        m_semaphore.unlock();
    }
}

#endif
