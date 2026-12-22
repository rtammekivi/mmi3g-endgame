/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CHBByteStreamC1Ev=0x0807dd08 _ZN13CHBByteStreamD1Ev=0x0807d524 _ZTV19CPersistencyDataSet=0x0954e554 _ZN19CPersistencyDataSetC1ERKhRK19CPersistencyVersionS4_RK13CHBByteStreamRKiS9_=0x08523280 _ZN19CPersistencyDataSetC1ER13CHBByteStream=0x08523358 */
#include "CPersistencyClientEntry.h"

extern const CHBTraceInfo tiDataSet __asm__("d_09cdf5d8");
extern const char sCtor[] __asm__("s_0954e564");
extern const char sCtorDataSize[] __asm__("s_0954e590");
extern const char sReadSize[] __asm__("s_0954e5a0");
extern const char sSetData[] __asm__("s_0954e5b0");
extern const char sSetDataSize[] __asm__("s_0954e5e8");

CHBInputStream &operator>>(CHBInputStream &stream, unsigned char &value) __asm__("FUN_0805e960");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned short &value) __asm__("FUN_0805e99c");
CHBStream &operator<<(CHBStream &stream, const unsigned char &value) __asm__("FUN_0805e97e");
CHBStream &operator<<(CHBStream &stream, const unsigned short &value) __asm__("FUN_0805e9ba");
CHBInputStream &readStorage(CHBInputStream &stream, int &storage) __asm__("FUN_08525658");
CHBInputStream &readStoreMode(CHBInputStream &stream, int &storeMode) __asm__("FUN_085256dc");
CHBStream &writeStorage(CHBStream &stream, const int &storage) __asm__("FUN_085256b4");
CHBStream &writeStoreMode(CHBStream &stream, const int &storeMode) __asm__("FUN_08525738");

CPersistencyDataSet::CPersistencyDataSet(const unsigned char &setId, const CPersistencyVersion &version,
                                         const CPersistencyVersion &interfaceVersion, const CHBByteStream &data,
                                         const int &storage, const int &storeMode)
    : m_setId(setId), m_majorVersion(version.majorVersion()), m_interfaceMajorVersion(interfaceVersion.majorVersion()),
      m_modified(1), m_storeMode(storeMode), m_storage(storage)
{
    CHBTrace trace(&tiDataSet);
    int id = setId;
    trace.info(sCtor, id, version.majorVersion(), interfaceVersion.majorVersion(), data.size());
    m_data.append(data, data.available());
    m_data.rewind();
    trace.info(sCtorDataSize, m_data.size());
}

CPersistencyDataSet::CPersistencyDataSet(CHBByteStream &stream)
    : m_modified(1), m_storeMode(5), m_storage(2)
{
    CHBTrace trace(&tiDataSet);
    stream >> m_setId;
    stream >> m_majorVersion;
    stream >> m_interfaceMajorVersion;
    readStorage(stream, m_storage);
    readStoreMode(stream, m_storeMode);
    m_data.append(stream, stream.available());
    m_data.rewind();
    trace.info(sReadSize, (unsigned short)m_data.size());
}

void CPersistencyDataSet::setData(const CPersistencyVersion &version, const CPersistencyVersion &interfaceVersion,
                                  const CHBByteStream &data, const int &storage, const int &storeMode)
{
    CHBTrace trace(&tiDataSet);
    unsigned char id = m_setId;
    trace.info(sSetData, id, version.majorVersion(), interfaceVersion.majorVersion(), data.size(), storage,
               storeMode);
    if (m_majorVersion != version.majorVersion() || m_interfaceMajorVersion != interfaceVersion.majorVersion()
        || (m_data == data) != 1 || m_storage != storage || m_storeMode != storeMode) {
        m_majorVersion = version.majorVersion();
        m_interfaceMajorVersion = interfaceVersion.majorVersion();
        m_data.clear();
        m_data.append(data, data.available());
        m_data.rewind();
        m_storage = storage;
        m_storeMode = storeMode;
        m_modified = 1;
        trace.info(sSetDataSize, m_data.size());
    }
}

CHBStream &operator<<(CHBStream &stream, const CPersistencyDataSet &dataSet)
{
    stream << dataSet.m_setId;
    stream << dataSet.m_majorVersion;
    stream << dataSet.m_interfaceMajorVersion;
    writeStorage(stream, dataSet.m_storage);
    writeStoreMode(stream, dataSet.m_storeMode);
    const unsigned char *data = dataSet.m_data.data();
    stream.write(data, dataSet.m_data.available());
    return stream;
}

CHBInputStream &readStorage(CHBInputStream &stream, int &storage)
{
    unsigned char value = 0;
    stream >> value;
    switch (value) {
    case 0:
        storage = 0;
        break;
    case 1:
        storage = 1;
        break;
    case 2:
        storage = 2;
        break;
    default:
        storage = 1;
        break;
    }
    return stream;
}

CHBInputStream &readStoreMode(CHBInputStream &stream, int &storeMode)
{
    unsigned char value = 0;
    stream >> value;
    switch (value) {
    case 3:
        storeMode = 3;
        break;
    case 4:
        storeMode = 4;
        break;
    case 5:
        storeMode = 5;
        break;
    default:
        storeMode = 5;
        break;
    }
    return stream;
}
