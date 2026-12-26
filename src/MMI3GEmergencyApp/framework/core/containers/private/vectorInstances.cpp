#include "framework/core/containers/THBPair.hpp"
#include "framework/core/containers/THBVector.hpp"
#include "framework/core/tscontainers/CHBString.hpp"

struct CHBServiceReference
{
    static CHBServiceReference const null;
};
struct SThreadUsage
{
    SThreadUsage();
    ~SThreadUsage();
    SThreadUsage& operator=(SThreadUsage const&);
    int mValues[6];
};
struct SProcessUsage
{
    int mValues[7];
};
class CHBComponentEntry;
class CHBComponentMux;
struct SMuxClient
{
    SMuxClient(CHBServiceReference const& reference = CHBServiceReference::null, int client = -1);
    ~SMuxClient() {}
    SMuxClient& operator=(SMuxClient const&);
    int mValues[3];
};
struct SProxyFactory
{
    int mValues[3];
};
class CHBProxyMux;
class CHBComponentInfo;
struct STimerEntry
{
    STimerEntry();
    int mValues[2];
};
class CHBTimer;
struct SContextEntry
{
    SContextEntry();
    ~SContextEntry();
    SContextEntry& operator=(SContextEntry const&);
    int mValues[2];
};
class IHBIODeviceServer;
struct STraceEntry
{
    int mValues[3];
};
struct SMetaInfoText
{
    SMetaInfoText();
    ~SMetaInfoText();
    SMetaInfoText& operator=(SMetaInfoText const&);
    int mValues[3];
};
struct SMetaInfoImage
{
    SMetaInfoImage();
    ~SMetaInfoImage();
    SMetaInfoImage& operator=(SMetaInfoImage const&);
    int mValues[6];
};
class SMetaInfoFile;
class CASWDLSource;
class CASWDLUpdateStep;
struct SScript
{
    SScript();
    ~SScript();
    SScript& operator=(SScript const&);
    int mValues[4];
};
struct CIniLineReference
{
    CIniLineReference(int value = 0);
    ~CIniLineReference();
    CIniLineReference& operator=(CIniLineReference const&);
    int mValue;
};
struct CIniSectionReference
{
    CIniSectionReference(int value = 0);
    ~CIniSectionReference();
    CIniSectionReference& operator=(CIniSectionReference const&);
    int mValue;
};
struct SFileAccessRequest
{
    SFileAccessRequest();
    ~SFileAccessRequest();
    SFileAccessRequest& operator=(SFileAccessRequest const&);
    int mValues[4];
};
struct SNotification
{
    SNotification();
    ~SNotification() {}
    SNotification& operator=(SNotification const&);
    int mValues[4];
};
struct SProxyReference
{
    SProxyReference();
    ~SProxyReference() {}
    SProxyReference& operator=(SProxyReference const&);
    int mValues[3];
};
struct SServiceEntry
{
    SServiceEntry(void* pService = 0, void* pStub = 0, int references = 0);
    int mValues[3];
};
class CHBServiceStub;

template SThreadUsage& THBVector<SThreadUsage>::get(int);
template void THBVector<SThreadUsage>::insert(int, int, SThreadUsage const*);
template void THBVector<SThreadUsage>::resize(int, SThreadUsage const&);
template SProcessUsage& THBVector<SProcessUsage>::get(int);
template void THBVector<SProcessUsage>::insert(int, int, SProcessUsage const*);
template void THBVector<SProcessUsage>::resize(int, SProcessUsage const&);
template UInt16& THBVector<UInt16>::get(int);
template void THBVector<UInt16>::insert(int, int, UInt16 const*);
template void THBVector<UInt16>::resize(int, UInt16 const&);
template UInt16 const& THBVector<UInt16>::get(int) const;
template void THBVector<CHBString>::insert(int, int, CHBString const*);
template void THBVector<CHBString>::resize(int, CHBString const&);
template CHBString& THBVector<CHBString>::get(int);
template void THBVector<CHBComponentEntry*>::resize(int, CHBComponentEntry* const&);
template CHBComponentMux*& THBVector<CHBComponentMux*>::get(int);
template SMuxClient& THBVector<SMuxClient>::get(int);
template void THBVector<SMuxClient>::erase(int, int);
template void THBVector<SMuxClient>::insert(int, int, SMuxClient const*);
template SProxyFactory const& THBVector<SProxyFactory>::get(int) const;
template CHBProxyMux* const& THBVector<CHBProxyMux*>::get(int) const;
template void THBVector<void*>::insert(int, int, void* const*);
template void THBVector<void*>::erase(int, int);
template THBPair<char const*, char const*>& THBVector<THBPair<char const*, char const*> >::get(int);
template void THBVector<THBPair<char const*, char const*> >::insert(int, int, THBPair<char const*, char const*> const*);
template THBPair<char const*, UInt32>& THBVector<THBPair<char const*, UInt32> >::get(int);
template void THBVector<THBPair<char const*, UInt32> >::insert(int, int, THBPair<char const*, UInt32> const*);
template THBPair<UInt32, UInt32> const& THBVector<THBPair<UInt32, UInt32> >::get(int) const;
template void THBVector<THBPair<UInt32, CHBComponentInfo const*> >::insert(int, int, THBPair<UInt32, CHBComponentInfo const*> const*);
template STimerEntry const& THBVector<STimerEntry>::get(int) const;
template STimerEntry& THBVector<STimerEntry>::get(int);
template void THBVector<STimerEntry>::insert(int, int, STimerEntry const*);
template void THBVector<STimerEntry>::erase(int, int);
template void THBVector<CHBTimer*>::resize(int, CHBTimer* const&);
template SContextEntry const& THBVector<SContextEntry>::get(int) const;
template SContextEntry& THBVector<SContextEntry>::get(int);
template void THBVector<SContextEntry>::insert(int, int, SContextEntry const*);
template void THBVector<SContextEntry>::erase(int, int);
template THBPair<int, THBPair<CHBString, IHBIODeviceServer*> > const& THBVector<THBPair<int, THBPair<CHBString, IHBIODeviceServer*> > >::get(int) const;
template STraceEntry& THBVector<STraceEntry>::get(int);
template void THBVector<STraceEntry>::insert(int, int, STraceEntry const*);
template void THBVector<STraceEntry>::resize(int, STraceEntry const&);
template THBVector<SMetaInfoText>::THBVector(int);
template void THBVector<SMetaInfoText>::insert(int, int, SMetaInfoText const*);
template void THBVector<SMetaInfoText>::resize(int, SMetaInfoText const&);
template SMetaInfoText& THBVector<SMetaInfoText>::get(int);
template SMetaInfoText const& THBVector<SMetaInfoText>::get(int) const;
template THBVector<SMetaInfoImage>::THBVector(int);
template void THBVector<SMetaInfoImage>::insert(int, int, SMetaInfoImage const*);
template void THBVector<SMetaInfoImage>::resize(int, SMetaInfoImage const&);
template SMetaInfoImage& THBVector<SMetaInfoImage>::get(int);
template SMetaInfoImage const& THBVector<SMetaInfoImage>::get(int) const;
template void THBVector<SMetaInfoFile*>::resize(int, SMetaInfoFile* const&);
template CASWDLSource*& THBVector<CASWDLSource*>::get(int);
template void THBVector<CASWDLUpdateStep*>::insert(int, int, CASWDLUpdateStep* const*);
template void THBVector<SScript>::insert(int, int, SScript const*);
template void THBVector<SScript>::resize(int, SScript const&);
template THBVector<CIniLineReference>::THBVector(int);
template void THBVector<CIniLineReference>::insert(int, int, CIniLineReference const*);
template void THBVector<CIniLineReference>::resize(int, CIniLineReference const&);
template void THBVector<CIniLineReference>::reserve(int);
template CIniLineReference& THBVector<CIniLineReference>::get(int);
template CIniLineReference const& THBVector<CIniLineReference>::get(int) const;
template THBVector<CIniSectionReference>::THBVector(int);
template void THBVector<CIniSectionReference>::insert(int, int, CIniSectionReference const*);
template CIniSectionReference& THBVector<CIniSectionReference>::get(int);
template UInt8 const& THBVector<UInt8>::get(int) const;
template void THBVector<UInt8>::resize(int, UInt8 const&);
template void THBVector<UInt8>::insert(int, int, UInt8 const*);
template void THBVector<UInt8>::reserve(int);
template SFileAccessRequest& THBVector<SFileAccessRequest>::get(int);
template void THBVector<SFileAccessRequest>::insert(int, int, SFileAccessRequest const*);
template SNotification const& THBVector<SNotification>::get(int) const;
template SNotification& THBVector<SNotification>::get(int);
template void THBVector<SNotification>::insert(int, int, SNotification const*);
template void THBVector<SNotification>::erase(int, int);
template SProxyReference const& THBVector<SProxyReference>::get(int) const;
template SProxyReference& THBVector<SProxyReference>::get(int);
template void THBVector<SProxyReference>::insert(int, int, SProxyReference const*);
template void THBVector<SProxyReference>::resize(int, SProxyReference const&);
template void THBVector<SProxyReference>::erase(int, int);
template SServiceEntry const& THBVector<SServiceEntry>::get(int) const;
template SServiceEntry& THBVector<SServiceEntry>::get(int);
template void THBVector<SServiceEntry>::insert(int, int, SServiceEntry const*);
template void THBVector<SServiceEntry>::erase(int, int);
template CHBServiceStub*& THBVector<CHBServiceStub*>::get(int);
