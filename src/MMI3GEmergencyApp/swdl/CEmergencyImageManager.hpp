#ifndef CEMERGENCYIMAGEMANAGER_HPP
#define CEMERGENCYIMAGEMANAGER_HPP

#include "swdl/CSwdlString.hpp"
#include "swdl/CSwdlVector.hpp"

struct SMetaInfoImage
{
    enum EType
    {
        IPL = 0,
        FPGA = 1,
        EMERGENCY_FPGA = 2,
        IFS_ROOT = 3,
        EMERGENCY_IFS = 5,
        EFS = 6,
        UNKNOWN = 8
    };

    CSwdlString mName;
    UInt32 mAddress;
    UInt32 mSize;
    Int32 mType;

    SMetaInfoImage();
    SMetaInfoImage& operator=(SMetaInfoImage const& rhs);
};

class CEmergencyImageManager
{
public:
    enum EError
    {
        ERROR_NONE = 0,
        ERROR_OVERLAPPING = 1,
        ERROR_INCONSISTENT = 2,
        ERROR_SECTOR_BORDER = 5,
        ERROR_ERASE = 6
    };

private:
    CSwdlVector<SMetaInfoImage> mOldImages;
    CSwdlVector<SMetaInfoImage> mNewImages;
    Int32 mError;
    CHBString mDevice;

    bool areImagesOverlapping(SMetaInfoImage const& first, SMetaInfoImage const& second) const;
    bool removeHeader(UInt32 address);
    bool isEfsHeader(UInt32 address);
    UInt32 getIfsSize(UInt32 address);
    Int32 getImageType(CSwdlString const& name);
    void printImages();
    bool isInNewImage(UInt32 address) const;
    SMetaInfoImage getNewIfsRoot() const;
    bool isImageMoved(SMetaInfoImage const& image, bool isNew) const;
    bool isImageRemoved(SMetaInfoImage const& image) const;
    bool checkIfOverwrittenImagesAreUpdated(SMetaInfoImage const& image) const;
    void readNewImages(CSwdlVector<SMetaInfoImage>& images);
    void readOldImages(CSwdlVector<SMetaInfoImage>& images);

public:
    CEmergencyImageManager(CHBString const& device);
    virtual ~CEmergencyImageManager();
    bool isImageUpdated(SMetaInfoImage const& image) const;
    bool eraseOrphanedEfsHeaders();
    bool checkConsistency();
    bool eraseOrphanedImageHeaders();
    bool isNewIfsRootOverwritingOldEmergencyIfs() const;
    CSwdlVector<SMetaInfoImage> const& getImages() const { return mNewImages; }
};

#endif
