#ifndef CHBCOMPONENTINFO_HPP
#define CHBCOMPONENTINFO_HPP

#include "framework/core/containers/THBMap.hpp"
#include "framework/debugcomm/component/CHBComponent.hpp"

class CHBComponentInfo;

typedef THBMap<HBComponentReference, CHBComponentInfo const*> InfoMap;

class CHBComponentInfo
{
private:
    char const* const mpName;
    THBMap<char const*, char const*> mComponentMappings;
    THBMap<char const*, char const*> mIODeviceId2MountPoint;
    THBMap<UInt32, UInt32> mLogDevMappings;
    THBMap<UInt32, UInt32> mMOSTDeviceMappings;
    THBMap<char const*, UInt32> mThread2ParamIndex;
    THBMap<char const*, char const*> mWorkerThreadNameMappings;
    CHBUInt32Vector mAllowedRegistryIndices;
    CHBUInt32Vector mDeclaredLogDevs;
    static CHBComponentInfo sNoComponentInfoAvailable;
    static InfoMap const* spMap;

public:
    char const* getName() const;
    static CHBComponentInfo const& getNull();
    static CHBComponentInfo const& getComponentInfo(HBComponentReference const& reference);
    static CHBComponentInfo const& getCurrent();

private:
    CHBComponentInfo(char const* pName);
    CHBComponentInfo(CHBComponentInfo const&);
};

inline char const* CHBComponentInfo::getName() const
{
    return mpName;
}

inline CHBComponentInfo const& CHBComponentInfo::getCurrent()
{
    return getComponentInfo(CHBComponent::getCurrentComponentReference());
}

#endif
