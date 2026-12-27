#ifndef CASWDLMOUNTWORKER_HPP
#define CASWDLMOUNTWORKER_HPP

#include "framework/core/oswrapper/CHBWorkerThread.hpp"
#include "framework/core/tscontainers/CHBString.hpp"

class CSwdlMount
{
public:
    enum EType
    {
        QNX4 = 0,
        CD = 1,
        FAT16 = 2,
        FAT32 = 3,
        EXT2 = 4,
        DOS = 5,
        IFS = 6,
        CIFS = 7,
        NFS = 8
    };

    CHBString mSource;
    CHBString mMountPoint;
    Int32 mFlags;
    Int32 mType;
    CHBString mOptions;

    CSwdlMount(CHBString const& source, CHBString const& mountPoint, Int32 flags, Int32 type, CHBString const& options);
    CSwdlMount(CSwdlMount const& mount);
    ~CSwdlMount();
    void setOptions(CHBString const& options) { mOptions = options; }
    Int32 getType() const { return mType; }
    char const* getTypeName() const;
};

class CASWDLMountWorker : public CHBWorkerThread
{
public:
    enum EAction
    {
        MOUNT = 0,
        REMOUNT = 1,
        UNMOUNT = 2
    };

private:
    UInt32 mRetries;
    EAction mAction;
    CSwdlMount mMount;

public:
    CASWDLMountWorker(EAction action, CSwdlMount const& mount);
    virtual ~CASWDLMountWorker();
    virtual Int32 execute();
};

#endif
