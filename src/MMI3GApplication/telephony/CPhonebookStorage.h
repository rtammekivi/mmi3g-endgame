#ifndef CPHONEBOOKSTORAGE_H
#define CPHONEBOOKSTORAGE_H

enum TelPhonebookStorage {
    STORAGE_SIM = 0,
    STORAGE_ME = 1,
    STORAGE_LAST_DIALED = 2,
    STORAGE_RECEIVED = 3,
    STORAGE_MISSED = 4,
    STORAGE_NONE = 5,
    STORAGE_SIMU_LAST_DIALED = 6,
    STORAGE_SIMU_RECEIVED = 7,
    STORAGE_SIMU_MISSED = 8,
    STORAGE_SIMU_MISSED_UNSEEN = 9,
    STORAGE_COMBINED_CALLS = 15
};

struct CPhonebookStorageDevice {
    TelPhonebookStorage m_storage;
    int m_deviceId;
};

struct CTelCallListDevice {
    TelPhonebookStorage m_list;
    int m_deviceId;
};

template <class T> class THBVector {
public:
    THBVector();
    THBVector(int capacity);
    THBVector(const THBVector &other);
    ~THBVector();
    int count() const { return m_count; }
    T &operator[](int i);
    const T &operator[](int i) const;
    void append(const T &value);
    void resize(int n, const T &fill);
    void remove(int from, int to);
    void removeAt(int i) { remove(i, i); }
    void removeAll() { resize(0, T()); }
    int indexOf(const T &value) const;
    int checkRange(int from, int to, int line) const;
    THBVector &operator=(const THBVector &other);

private:
    int m_count;
    int m_capacity;
    T *m_data;
    T m_default;
};

typedef THBVector<TelPhonebookStorage> CPhonebookStorageList;
typedef THBVector<CPhonebookStorageDevice> CPhonebookStorageDeviceList;
typedef THBVector<CTelCallListDevice> CTelCallListDeviceList;

#endif
