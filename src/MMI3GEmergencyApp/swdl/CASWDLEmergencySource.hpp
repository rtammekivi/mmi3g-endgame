#ifndef CASWDLEMERGENCYSOURCE_HPP
#define CASWDLEMERGENCYSOURCE_HPP

#include "swdl/CASWDLFileAccess.hpp"
#include "swdl/CSwdlString.hpp"
#include "swdl/CSwdlVector.hpp"

enum ESwdlMedium
{
    MEDIUM_NONE = 0,
    MEDIUM_NFS = 2,
    MEDIUM_CD = 3,
    MEDIUM_USB = 4,
    MEDIUM_SD = 5
};

class ISwdlMountListener
{
public:
    ISwdlMountListener();
    virtual ~ISwdlMountListener();
    virtual void onMounted(bool success) = 0;
    virtual void onUnmounted(bool success);
};

class CASWDLEmergencySource
{
private:
    Int32 mData[14];
    ESwdlMedium mMedium;
    Int32 mData1[37];

public:
    CASWDLEmergencySource(ISwdlMountListener* pListener);
    virtual ~CASWDLEmergencySource();
    void setFileAccess(CASWDLFileAccess* pFileAccess);
    void setPath(CSwdlString const& path);
    void setUseSubDirs(bool useSubDirs);
    bool parse(CSwdlVector<CSwdlString> const& lines);
    void mount(ESwdlMedium const& medium);
    ESwdlMedium const& getMedium() const { return mMedium; }
};

#endif
