#include "swdl/CSPEmergencySwdlDevCtrlProxy.hpp"

static CHBVersion const sFrameworkVersion(0, 2);

static UInt32 const sRequestIndices[] = { 0 };
static UInt32 const sRequests[] = { REQUEST_START_UPDATE };
static SHBProxyInfo sInfo;

Int32 CSPEmergencySwdlDevCtrlProxy::startUpdate(CHBClientBase* pClient, UInt8 const hwSample, UInt8 const hwVariant)
{
    registerRequest(REQUEST_START_UPDATE, ++mRequestID, pClient);
    CSPEmergencySwdlDevCtrlRequestEvent* pEvent = createRequest(0);
    pEvent->getData().setHwIndex(hwSample);
    pEvent->getData().setHwVariant(hwVariant);
    pEvent->mRequestID = mRequestID;
    sendRequest(pEvent);
    return mRequestID;
}

SHBProxyInfo const& CSPEmergencySwdlDevCtrlProxy::getInfo()
{
    static bool sIsInitialized = false;
    static UInt32 const* spRequestIndices = 0;
    static UInt32 const* spRequests = 0;
    if (!sIsInitialized)
    {
        spRequestIndices = sRequestIndices;
        spRequests = sRequests;
        sInfo.mMajorVersion = 1;
        sInfo.mMinorVersion = 1;
        sInfo.mNumAttributes = 15;
        sInfo.mNumRequests = 1;
        sInfo.mpRequestIndices = spRequestIndices;
        sInfo.mpRequests = spRequests;
        sInfo.mNumResponses = 1;
        sInfo.mReserved = 0;
        sIsInitialized = true;
    }
    return sInfo;
}

CSPEmergencySwdlDevCtrlProxy::CSPEmergencySwdlDevCtrlProxy(char const* pName, UInt32 instance)
    : CHBProxyBase(pName, instance, 17, getInfo(), &mPhaseState, &mSuccessState)
{
}

CHBProxyBase* CSPEmergencySwdlDevCtrlProxy::create(char const* pName, UInt32 instance)
{
    return new CSPEmergencySwdlDevCtrlProxy(pName, instance);
}

CSPEmergencySwdlDevCtrlProxy::~CSPEmergencySwdlDevCtrlProxy()
{
    close();
}

void CSPEmergencySwdlDevCtrlProxy::handleMessage(CSPEmergencySwdlDevCtrlResponseEvent const& event)
{
    UInt32 type = event.mType;
    UInt32 id = event.mAttribute;
    UInt32 attribute = id;
    bool isValid = false;
    switch (type)
    {
    case SERVICE_ATTRIBUTE:
        isValid = true;
    case SERVICE_ATTRIBUTE_INVALID:
        setAttributeState(id, isValid ? ATTRIBUTE_VALID : ATTRIBUTE_UNKNOWN);
        if (!isValid)
        {
            mLastError = event.mError;
        }
        else
        {
            switch (id)
            {
            case ATTRIBUTE_VERSION:
                mVersion = event.getVersion();
                break;
            case ATTRIBUTE_PHASE:
                mPhase = event.getData().getPhase();
                break;
            case ATTRIBUTE_ERROR:
                mError = event.getData().getError();
                break;
            case ATTRIBUTE_PROGRESS:
                mProgress = event.getData().getProgress();
                break;
            case ATTRIBUTE_IMAGE_INDEX:
                mImageIndex = event.getData().getImageIndex();
                break;
            case ATTRIBUTE_MAX_IMAGES:
                mMaxImages = event.getData().getMaxImages();
                break;
            case ATTRIBUTE_IMAGE_NAME:
                mImageName = event.getData().getImageName();
                break;
            case ATTRIBUTE_DEVICE_NAME:
                mDeviceName = event.getData().getDeviceName();
                break;
            case ATTRIBUTE_RELEASE_VERSION:
                mReleaseVersion = event.getData().getReleaseVersion();
                break;
            case ATTRIBUTE_RESERVED:
                mReserved = event.getData().getReserved();
                break;
            case ATTRIBUTE_REGION:
                mRegion = event.getData().getRegion();
                break;
            case ATTRIBUTE_VARIANT:
                mVariant = event.getData().getVariant();
                break;
            case ATTRIBUTE_FILE_ACCESS_STATUS:
                mFileAccessStatus = event.getData().getFileAccessStatus();
                break;
            case ATTRIBUTE_FILE_ACCESS_TYPE:
                mFileAccessType = event.getData().getFileAccessType();
                break;
            case ATTRIBUTE_FILE_ACCESS_NAME:
                mFileAccessName = event.getData().getFileAccessName();
                break;
            case ATTRIBUTE_FILE_ACCESS_DURATION:
                mFileAccessDuration = event.getData().getFileAccessDuration();
                break;
            }
        }
        break;
    case SERVICE_RESPONSE:
        isValid = true;
    case SERVICE_RESPONSE_INVALID:
        setAttributeState(id, isValid ? ATTRIBUTE_VALID : ATTRIBUTE_UNKNOWN);
        if (!isValid)
        {
            mLastError = event.mError;
        }
        else
        {
            if (id == REQUEST_START_UPDATE)
            {
                mSuccess = event.getData().isSuccess();
            }
        }
        break;
    case SERVICE_REQUEST_FAILED:
        mLastError = event.mError;
    case SERVICE_REQUEST_BUSY:
    {
        UInt32 request = sInfo.mpRequests[id];
        if (request < ATTRIBUTE_PHASE)
        {
            setAttributeState(request, ATTRIBUTE_UNKNOWN);
            attribute = request;
        }
        break;
    }
    }
    dispatch(attribute, id, type, event.mRequestID);
}
