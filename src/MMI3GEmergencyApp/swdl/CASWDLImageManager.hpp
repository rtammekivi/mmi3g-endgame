#ifndef CASWDLIMAGEMANAGER_HPP
#define CASWDLIMAGEMANAGER_HPP

#include "swdl/CSwdlString.hpp"
#include "swdl/CSwdlVector.hpp"

struct SMetaInfoImage
{
    CSwdlString mName;
    UInt32 mAddress;
    UInt32 mSize;
    Int32 mType;

    SMetaInfoImage();
    SMetaInfoImage(SMetaInfoImage const& image);
    ~SMetaInfoImage();
    SMetaInfoImage& operator=(SMetaInfoImage const& image);
};

class CASWDLImageManager
{
private:
    Int32 mData[10];
    CSwdlVector<SMetaInfoImage> mImages;
    Int32 mReserved[2];

public:
    CASWDLImageManager(CHBString const& device);
    virtual ~CASWDLImageManager();
    bool isUpdateNeeded(CSwdlString const& name);
    bool eraseFpgaHeaders();
    bool checkConsistency();
    bool eraseOrphanedHeaders();
    bool isEmergencyOverwritten();
    CSwdlVector<SMetaInfoImage> const& getImages() const { return mImages; }
};

#endif
