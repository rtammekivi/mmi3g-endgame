#include "swdl/CSPEmergencySwdlDevCtrlClientBase.hpp"
#include "swdl/CSPEmergencySwdlDevCtrlProxy.hpp"

CSPEmergencySwdlDevCtrlClientBase::CSPEmergencySwdlDevCtrlClientBase(char const* pName)
    : mpProxy(0),
      mRequestID(0)
{
    mpProxy = CSPEmergencySwdlDevCtrlProxy::attach(pName, this);
    if (mpProxy == 0)
    {
#line 41
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
    }
}

CSPEmergencySwdlDevCtrlClientBase::~CSPEmergencySwdlDevCtrlClientBase()
{
    if (mpProxy == 0)
    {
#line 48
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
    }
    else
    {
        mpProxy->detach(this);
        mpProxy->removeListener(this);
        mpProxy = 0;
    }
}

void CSPEmergencySwdlDevCtrlClientBase::onPhase(Int32 const&, EHBAttributeState const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onError(Int32 const&, EHBAttributeState const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onProgress(UInt8 const&, EHBAttributeState const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onImageIndex(UInt8 const&, EHBAttributeState const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onMaxImages(UInt8 const&, EHBAttributeState const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onImageName(CHBString const&, EHBAttributeState const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onDeviceName(CHBString const&, EHBAttributeState const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onReleaseVersion(UInt32 const&, EHBAttributeState const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onReserved(CHBString const&, EHBAttributeState const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onRegion(CHBString const&, EHBAttributeState const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onVariant(CHBString const&, EHBAttributeState const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onFileAccessStatus(bool const&, EHBAttributeState const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onFileAccessType(bool const&, EHBAttributeState const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onFileAccessName(CHBString const&, EHBAttributeState const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onFileAccessDuration(UInt32 const&, EHBAttributeState const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onRequestRejected(UInt32, Int32 const&)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onFinished(bool)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onRequestError(Int32)
{
    onServiceNotImplemented();
}

void CSPEmergencySwdlDevCtrlClientBase::onServiceAvailable(UInt32)
{
}

void CSPEmergencySwdlDevCtrlClientBase::onServiceUnavailable(UInt32)
{
}

void CSPEmergencySwdlDevCtrlClientBase::onMessage(CHBServiceNotificationEvent const& event)
{
    if (mpProxy == 0)
    {
#line 228
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return;
    }
    UInt32 type = event.mType;
    UInt32 attribute = event.mAttribute;
    Int32 requestID = event.mRequestID;
    mRequestID = requestID;
    EHBAttributeState state;
    switch (type)
    {
    case SERVICE_ATTRIBUTE:
    case SERVICE_ATTRIBUTE_INVALID:
        switch (attribute)
        {
        case ATTRIBUTE_PHASE:
            state = mpProxy->mPhaseState;
            onPhase(mpProxy->mPhase, state);
            break;
        case ATTRIBUTE_ERROR:
            state = mpProxy->mErrorState;
            onError(mpProxy->mError, state);
            break;
        case ATTRIBUTE_PROGRESS:
            state = mpProxy->mProgressState;
            onProgress(mpProxy->mProgress, state);
            break;
        case ATTRIBUTE_IMAGE_INDEX:
            state = mpProxy->mImageIndexState;
            onImageIndex(mpProxy->mImageIndex, state);
            break;
        case ATTRIBUTE_MAX_IMAGES:
            state = mpProxy->mMaxImagesState;
            onMaxImages(mpProxy->mMaxImages, state);
            break;
        case ATTRIBUTE_IMAGE_NAME:
            state = mpProxy->mImageNameState;
            onImageName(mpProxy->mImageName, state);
            break;
        case ATTRIBUTE_DEVICE_NAME:
            state = mpProxy->mDeviceNameState;
            onDeviceName(mpProxy->mDeviceName, state);
            break;
        case ATTRIBUTE_RELEASE_VERSION:
            state = mpProxy->mReleaseVersionState;
            onReleaseVersion(mpProxy->mReleaseVersion, state);
            break;
        case ATTRIBUTE_RESERVED:
            state = mpProxy->mReservedState;
            onReserved(mpProxy->mReserved, state);
            break;
        case ATTRIBUTE_REGION:
            state = mpProxy->mRegionState;
            onRegion(mpProxy->mRegion, state);
            break;
        case ATTRIBUTE_VARIANT:
            state = mpProxy->mVariantState;
            onVariant(mpProxy->mVariant, state);
            break;
        case ATTRIBUTE_FILE_ACCESS_STATUS:
            state = mpProxy->mFileAccessStatusState;
            onFileAccessStatus(mpProxy->mFileAccessStatus, state);
            break;
        case ATTRIBUTE_FILE_ACCESS_TYPE:
            state = mpProxy->mFileAccessTypeState;
            onFileAccessType(mpProxy->mFileAccessType, state);
            break;
        case ATTRIBUTE_FILE_ACCESS_NAME:
            state = mpProxy->mFileAccessNameState;
            onFileAccessName(mpProxy->mFileAccessName, state);
            break;
        case ATTRIBUTE_FILE_ACCESS_DURATION:
            state = mpProxy->mFileAccessDurationState;
            onFileAccessDuration(mpProxy->mFileAccessDuration, state);
            break;
        }
        break;
    case SERVICE_REQUEST_FAILED:
    case SERVICE_REQUEST_BUSY:
    {
        Int32 const& error = mpProxy->mLastError;
        switch (attribute)
        {
        case 0:
            onRequestRejected(type, error);
            break;
        }
        break;
    }
    case SERVICE_RESPONSE:
    case SERVICE_RESPONSE_INVALID:
        bool isHandled = false;
        switch (attribute)
        {
        case REQUEST_START_UPDATE:
            if (type == SERVICE_RESPONSE)
            {
                bool isValid = true;
                EHBAttributeState successState = mpProxy->mSuccessState;
                bool const& success = mpProxy->mSuccess;
                isValid = isValid && successState == ATTRIBUTE_VALID;
                if (isValid)
                {
                    onFinished(success);
                    isHandled = true;
                }
            }
            break;
        }
        if (!isHandled)
        {
            onRequestError(attribute);
        }
        break;
    }
}
