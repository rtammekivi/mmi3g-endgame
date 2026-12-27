#include "swdl/CSPEmergencySwdlDevCtrlStub.hpp"

static CHBVersion const sFrameworkVersion(0, 2);

CSPEmergencySwdlDevCtrlStub::CSPEmergencySwdlDevCtrlStub()
    : CHBStubBase("SPEmergencySwdlDevCtrl", 17),
      mPhaseState(ATTRIBUTE_INVALID),
      mErrorState(ATTRIBUTE_INVALID),
      mProgressState(ATTRIBUTE_INVALID),
      mImageIndexState(ATTRIBUTE_INVALID),
      mMaxImagesState(ATTRIBUTE_INVALID),
      mImageNameState(ATTRIBUTE_INVALID),
      mDeviceNameState(ATTRIBUTE_INVALID),
      mReleaseVersionState(ATTRIBUTE_INVALID),
      mReservedState(ATTRIBUTE_INVALID),
      mRegionState(ATTRIBUTE_INVALID),
      mVariantState(ATTRIBUTE_INVALID),
      mFileAccessStatusState(ATTRIBUTE_INVALID),
      mFileAccessTypeState(ATTRIBUTE_INVALID),
      mFileAccessNameState(ATTRIBUTE_INVALID),
      mFileAccessDurationState(ATTRIBUTE_INVALID)
{
}

CSPEmergencySwdlDevCtrlStub::~CSPEmergencySwdlDevCtrlStub()
{
}

CHBVersion CSPEmergencySwdlDevCtrlStub::getVersion() const
{
    return CHBVersion(0, 1);
}

void CSPEmergencySwdlDevCtrlStub::sendBusy(SServiceNotification const& notification)
{
    CSPEmergencySwdlDevCtrlResponseEvent* pEvent = new CSPEmergencySwdlDevCtrlResponseEvent(notification.mClient,
        SERVICE_REQUEST_BUSY, notification.mAttribute);
    pEvent->mRequestID = notification.mRequestID;
    send(pEvent);
}

bool CSPEmergencySwdlDevCtrlStub::acceptRequest(SServiceNotification& notification, UInt32 request, Int32 requestID)
{
    bool isAccepted = false;
    if (isRequestPending(request))
    {
        notification.mRequestID = requestID;
        sendBusy(notification);
    }
    else
    {
        addRequest(notification, requestID, request);
        isAccepted = true;
    }
    return isAccepted;
}

void CSPEmergencySwdlDevCtrlStub::processRequest(CSPEmergencySwdlDevCtrlRequestEvent const& event)
{
    SServiceNotification notification(event.mAttribute, 0, event.getSource());
    if (event.mType == SERVICE_REQUEST)
    {
        switch (event.mAttribute)
        {
        case 0:
            if (acceptRequest(notification, REQUEST_START_UPDATE, event.mRequestID))
            {
                startUpdate(event.getData().mHwIndex, event.getData().mHwVariant);
            }
            break;
        }
        mpCurrent = 0;
    }
}

CSPEmergencySwdlDevCtrlResponseEvent* CSPEmergencySwdlDevCtrlStub::createResponse(
    SServiceNotification const& notification)
{
    return new CSPEmergencySwdlDevCtrlResponseEvent(notification.mClient, SERVICE_ATTRIBUTE, notification.mAttribute);
}

void CSPEmergencySwdlDevCtrlStub::sendFinished(bool const& success)
{
    Int32 position = findNotification(REQUEST_START_UPDATE);
    if (position < 0)
    {
        return;
    }
    CHBServiceReference const& client = mNotifications[position].mClient;
    CSPEmergencySwdlDevCtrlResponseEvent* pEvent = new CSPEmergencySwdlDevCtrlResponseEvent(client,
        SERVICE_RESPONSE, REQUEST_START_UPDATE);
    pEvent->getData().setSuccess(success);
    sendResponse(position, pEvent);
}
void CSPEmergencySwdlDevCtrlStub::notify(UInt32 attribute)
{
    Int32 position;
    switch (attribute)
    {
    case ATTRIBUTE_PHASE:
        mPhaseState = ATTRIBUTE_VALID;
        position = findNotification(attribute);
        if (position >= 0)
        {
            CSPEmergencySwdlDevCtrlResponseEvent* pEvent = createResponse(mNotifications[position]);
            pEvent->getData().setPhase(mPhase);
            sendAttribute(position, pEvent);
        }
        break;
    case ATTRIBUTE_ERROR:
        mErrorState = ATTRIBUTE_VALID;
        position = findNotification(attribute);
        if (position >= 0)
        {
            CSPEmergencySwdlDevCtrlResponseEvent* pEvent = createResponse(mNotifications[position]);
            pEvent->getData().setError(mError);
            sendAttribute(position, pEvent);
        }
        break;
    case ATTRIBUTE_PROGRESS:
        mProgressState = ATTRIBUTE_VALID;
        position = findNotification(attribute);
        if (position >= 0)
        {
            CSPEmergencySwdlDevCtrlResponseEvent* pEvent = createResponse(mNotifications[position]);
            pEvent->getData().setProgress(mProgress);
            sendAttribute(position, pEvent);
        }
        break;
    case ATTRIBUTE_IMAGE_INDEX:
        mImageIndexState = ATTRIBUTE_VALID;
        position = findNotification(attribute);
        if (position >= 0)
        {
            CSPEmergencySwdlDevCtrlResponseEvent* pEvent = createResponse(mNotifications[position]);
            pEvent->getData().setImageIndex(mImageIndex);
            sendAttribute(position, pEvent);
        }
        break;
    case ATTRIBUTE_MAX_IMAGES:
        mMaxImagesState = ATTRIBUTE_VALID;
        position = findNotification(attribute);
        if (position >= 0)
        {
            CSPEmergencySwdlDevCtrlResponseEvent* pEvent = createResponse(mNotifications[position]);
            pEvent->getData().setMaxImages(mMaxImages);
            sendAttribute(position, pEvent);
        }
        break;
    case ATTRIBUTE_IMAGE_NAME:
        mImageNameState = ATTRIBUTE_VALID;
        position = findNotification(attribute);
        if (position >= 0)
        {
            CSPEmergencySwdlDevCtrlResponseEvent* pEvent = createResponse(mNotifications[position]);
            pEvent->getData().setImageName(mImageName);
            sendAttribute(position, pEvent);
        }
        break;
    case ATTRIBUTE_DEVICE_NAME:
        mDeviceNameState = ATTRIBUTE_VALID;
        position = findNotification(attribute);
        if (position >= 0)
        {
            CSPEmergencySwdlDevCtrlResponseEvent* pEvent = createResponse(mNotifications[position]);
            pEvent->getData().setDeviceName(mDeviceName);
            sendAttribute(position, pEvent);
        }
        break;
    case ATTRIBUTE_RELEASE_VERSION:
        mReleaseVersionState = ATTRIBUTE_VALID;
        position = findNotification(attribute);
        if (position >= 0)
        {
            CSPEmergencySwdlDevCtrlResponseEvent* pEvent = createResponse(mNotifications[position]);
            pEvent->getData().setReleaseVersion(mReleaseVersion);
            sendAttribute(position, pEvent);
        }
        break;
    case ATTRIBUTE_RESERVED:
        mReservedState = ATTRIBUTE_VALID;
        position = findNotification(attribute);
        if (position >= 0)
        {
            CSPEmergencySwdlDevCtrlResponseEvent* pEvent = createResponse(mNotifications[position]);
            pEvent->getData().setReserved(mReserved);
            sendAttribute(position, pEvent);
        }
        break;
    case ATTRIBUTE_REGION:
        mRegionState = ATTRIBUTE_VALID;
        position = findNotification(attribute);
        if (position >= 0)
        {
            CSPEmergencySwdlDevCtrlResponseEvent* pEvent = createResponse(mNotifications[position]);
            pEvent->getData().setRegion(mRegion);
            sendAttribute(position, pEvent);
        }
        break;
    case ATTRIBUTE_VARIANT:
        mVariantState = ATTRIBUTE_VALID;
        position = findNotification(attribute);
        if (position >= 0)
        {
            CSPEmergencySwdlDevCtrlResponseEvent* pEvent = createResponse(mNotifications[position]);
            pEvent->getData().setVariant(mVariant);
            sendAttribute(position, pEvent);
        }
        break;
    case ATTRIBUTE_FILE_ACCESS_STATUS:
        mFileAccessStatusState = ATTRIBUTE_VALID;
        position = findNotification(attribute);
        if (position >= 0)
        {
            CSPEmergencySwdlDevCtrlResponseEvent* pEvent = createResponse(mNotifications[position]);
            pEvent->getData().setFileAccessStatus(mFileAccessStatus);
            sendAttribute(position, pEvent);
        }
        break;
    case ATTRIBUTE_FILE_ACCESS_TYPE:
        mFileAccessTypeState = ATTRIBUTE_VALID;
        position = findNotification(attribute);
        if (position >= 0)
        {
            CSPEmergencySwdlDevCtrlResponseEvent* pEvent = createResponse(mNotifications[position]);
            pEvent->getData().setFileAccessType(mFileAccessType);
            sendAttribute(position, pEvent);
        }
        break;
    case ATTRIBUTE_FILE_ACCESS_NAME:
        mFileAccessNameState = ATTRIBUTE_VALID;
        position = findNotification(attribute);
        if (position >= 0)
        {
            CSPEmergencySwdlDevCtrlResponseEvent* pEvent = createResponse(mNotifications[position]);
            pEvent->getData().setFileAccessName(mFileAccessName);
            sendAttribute(position, pEvent);
        }
        break;
    case ATTRIBUTE_FILE_ACCESS_DURATION:
        mFileAccessDurationState = ATTRIBUTE_VALID;
        position = findNotification(attribute);
        if (position >= 0)
        {
            CSPEmergencySwdlDevCtrlResponseEvent* pEvent = createResponse(mNotifications[position]);
            pEvent->getData().setFileAccessDuration(mFileAccessDuration);
            sendAttribute(position, pEvent);
        }
        break;
    }
}

void CSPEmergencySwdlDevCtrlStub::setFileAccessDuration(UInt32 value)
{
    if (mFileAccessDurationState != ATTRIBUTE_VALID || !(mFileAccessDuration == value))
    {
        mFileAccessDuration = value;
        notify(ATTRIBUTE_FILE_ACCESS_DURATION);
    }
}

void CSPEmergencySwdlDevCtrlStub::setFileAccessName(CHBString const& value)
{
    if (mFileAccessNameState != ATTRIBUTE_VALID || !(mFileAccessName == value))
    {
        mFileAccessName = value;
        notify(ATTRIBUTE_FILE_ACCESS_NAME);
    }
}

void CSPEmergencySwdlDevCtrlStub::setFileAccessType(bool value)
{
    if (mFileAccessTypeState != ATTRIBUTE_VALID || !(mFileAccessType == value))
    {
        mFileAccessType = value;
        notify(ATTRIBUTE_FILE_ACCESS_TYPE);
    }
}

void CSPEmergencySwdlDevCtrlStub::setFileAccessStatus(bool value)
{
    if (mFileAccessStatusState != ATTRIBUTE_VALID || !(mFileAccessStatus == value))
    {
        mFileAccessStatus = value;
        notify(ATTRIBUTE_FILE_ACCESS_STATUS);
    }
}

void CSPEmergencySwdlDevCtrlStub::setVariant(CHBString const& value)
{
    if (mVariantState != ATTRIBUTE_VALID || !(mVariant == value))
    {
        mVariant = value;
        notify(ATTRIBUTE_VARIANT);
    }
}

void CSPEmergencySwdlDevCtrlStub::setRegion(CHBString const& value)
{
    if (mRegionState != ATTRIBUTE_VALID || !(mRegion == value))
    {
        mRegion = value;
        notify(ATTRIBUTE_REGION);
    }
}

void CSPEmergencySwdlDevCtrlStub::setReserved(CHBString const& value)
{
    if (mReservedState != ATTRIBUTE_VALID || !(mReserved == value))
    {
        mReserved = value;
        notify(ATTRIBUTE_RESERVED);
    }
}

void CSPEmergencySwdlDevCtrlStub::setReleaseVersion(UInt32 value)
{
    if (mReleaseVersionState != ATTRIBUTE_VALID || !(mReleaseVersion == value))
    {
        mReleaseVersion = value;
        notify(ATTRIBUTE_RELEASE_VERSION);
    }
}

void CSPEmergencySwdlDevCtrlStub::setDeviceName(CHBString const& value)
{
    if (mDeviceNameState != ATTRIBUTE_VALID || !(mDeviceName == value))
    {
        mDeviceName = value;
        notify(ATTRIBUTE_DEVICE_NAME);
    }
}

void CSPEmergencySwdlDevCtrlStub::setImageName(CHBString const& value)
{
    if (mImageNameState != ATTRIBUTE_VALID || !(mImageName == value))
    {
        mImageName = value;
        notify(ATTRIBUTE_IMAGE_NAME);
    }
}

void CSPEmergencySwdlDevCtrlStub::setMaxImages(UInt8 value)
{
    if (mMaxImagesState != ATTRIBUTE_VALID || !(mMaxImages == value))
    {
        mMaxImages = value;
        notify(ATTRIBUTE_MAX_IMAGES);
    }
}

void CSPEmergencySwdlDevCtrlStub::setImageIndex(UInt8 value)
{
    if (mImageIndexState != ATTRIBUTE_VALID || !(mImageIndex == value))
    {
        mImageIndex = value;
        notify(ATTRIBUTE_IMAGE_INDEX);
    }
}

void CSPEmergencySwdlDevCtrlStub::setProgress(UInt8 value)
{
    if (mProgressState != ATTRIBUTE_VALID || !(mProgress == value))
    {
        mProgress = value;
        notify(ATTRIBUTE_PROGRESS);
    }
}

void CSPEmergencySwdlDevCtrlStub::setError(Int32 const& value)
{
    if (mErrorState != ATTRIBUTE_VALID || !(mError == value))
    {
        mError = static_cast<ESwdlError>(value);
        notify(ATTRIBUTE_ERROR);
    }
}

void CSPEmergencySwdlDevCtrlStub::setPhase(Int32 const& value)
{
    if (mPhaseState != ATTRIBUTE_VALID || !(mPhase == value))
    {
        mPhase = static_cast<ESwdlPhase>(value);
        notify(ATTRIBUTE_PHASE);
    }
}

void CSPEmergencySwdlDevCtrlStub::processSubscription(CHBServiceRequestEvent const& event)
{
    UInt32 type = event.mType;
    if (type == SERVICE_CLIENT_REMOVED)
    {
        Int32 attributes[19];
        Int32 count = 19;
        removeClient(event.mSource, attributes, count);
        for (Int32 i = 0; i < count; ++i)
        {
            if (mNotifications.find(SServiceNotification(attributes[i])) < 0)
            {
                onUnsubscribed(attributes[i]);
            }
        }
        return;
    }
    SServiceNotification notification(event.mAttribute, 0, event.getSource());
    SServiceNotification anyRequest(event.mAttribute);
    if (type == SERVICE_UNSUBSCRIBE)
    {
        if (mNotifications.find(notification) >= 0)
        {
            mNotifications.remove(notification);
            if (mNotifications.find(anyRequest) < 0)
            {
                UInt32 attribute = event.mAttribute;
                onUnsubscribed(attribute);
            }
        }
    }
    if (type == SERVICE_SUBSCRIBE)
    {
        if (mNotifications.find(anyRequest) < 0)
        {
            UInt32 attribute = event.mAttribute;
            onSubscribed(attribute);
        }
        mNotifications.insert(notification);
        CSPEmergencySwdlDevCtrlResponseEvent* pEvent = 0;
        switch (event.mAttribute)
        {
        case ATTRIBUTE_VERSION:
            pEvent = createResponse(notification);
            pEvent->setVersion(getVersion());
            break;
        case ATTRIBUTE_PHASE:
            if (mPhaseState == ATTRIBUTE_VALID)
            {
                pEvent = createResponse(notification);
                pEvent->getData().setPhase(mPhase);
            }
            break;
        case ATTRIBUTE_ERROR:
            if (mErrorState == ATTRIBUTE_VALID)
            {
                pEvent = createResponse(notification);
                pEvent->getData().setError(mError);
            }
            break;
        case ATTRIBUTE_PROGRESS:
            if (mProgressState == ATTRIBUTE_VALID)
            {
                pEvent = createResponse(notification);
                pEvent->getData().setProgress(mProgress);
            }
            break;
        case ATTRIBUTE_IMAGE_INDEX:
            if (mImageIndexState == ATTRIBUTE_VALID)
            {
                pEvent = createResponse(notification);
                pEvent->getData().setImageIndex(mImageIndex);
            }
            break;
        case ATTRIBUTE_MAX_IMAGES:
            if (mMaxImagesState == ATTRIBUTE_VALID)
            {
                pEvent = createResponse(notification);
                pEvent->getData().setMaxImages(mMaxImages);
            }
            break;
        case ATTRIBUTE_IMAGE_NAME:
            if (mImageNameState == ATTRIBUTE_VALID)
            {
                pEvent = createResponse(notification);
                pEvent->getData().setImageName(mImageName);
            }
            break;
        case ATTRIBUTE_DEVICE_NAME:
            if (mDeviceNameState == ATTRIBUTE_VALID)
            {
                pEvent = createResponse(notification);
                pEvent->getData().setDeviceName(mDeviceName);
            }
            break;
        case ATTRIBUTE_RELEASE_VERSION:
            if (mReleaseVersionState == ATTRIBUTE_VALID)
            {
                pEvent = createResponse(notification);
                pEvent->getData().setReleaseVersion(mReleaseVersion);
            }
            break;
        case ATTRIBUTE_RESERVED:
            if (mReservedState == ATTRIBUTE_VALID)
            {
                pEvent = createResponse(notification);
                pEvent->getData().setReserved(mReserved);
            }
            break;
        case ATTRIBUTE_REGION:
            if (mRegionState == ATTRIBUTE_VALID)
            {
                pEvent = createResponse(notification);
                pEvent->getData().setRegion(mRegion);
            }
            break;
        case ATTRIBUTE_VARIANT:
            if (mVariantState == ATTRIBUTE_VALID)
            {
                pEvent = createResponse(notification);
                pEvent->getData().setVariant(mVariant);
            }
            break;
        case ATTRIBUTE_FILE_ACCESS_STATUS:
            if (mFileAccessStatusState == ATTRIBUTE_VALID)
            {
                pEvent = createResponse(notification);
                pEvent->getData().setFileAccessStatus(mFileAccessStatus);
            }
            break;
        case ATTRIBUTE_FILE_ACCESS_TYPE:
            if (mFileAccessTypeState == ATTRIBUTE_VALID)
            {
                pEvent = createResponse(notification);
                pEvent->getData().setFileAccessType(mFileAccessType);
            }
            break;
        case ATTRIBUTE_FILE_ACCESS_NAME:
            if (mFileAccessNameState == ATTRIBUTE_VALID)
            {
                pEvent = createResponse(notification);
                pEvent->getData().setFileAccessName(mFileAccessName);
            }
            break;
        case ATTRIBUTE_FILE_ACCESS_DURATION:
            if (mFileAccessDurationState == ATTRIBUTE_VALID)
            {
                pEvent = createResponse(notification);
                pEvent->getData().setFileAccessDuration(mFileAccessDuration);
            }
            break;
        }
        if (pEvent != 0)
        {
            send(pEvent);
        }
    }
}
