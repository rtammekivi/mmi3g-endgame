#ifndef CGRAPHICSINTERFACE_HPP
#define CGRAPHICSINTERFACE_HPP

#include "onoff/gf.h"
#include "onoff/IEmergencyDisplay.hpp"
#include "onoff/t2k.h"

class CGraphicsInterface : public IEmergencyDisplay
{
private:
    char mHeadline[100];
    char mDevice[100];
    char mImage[100];
    char mPhase[100];
    char mMessage[100];
    Int32 mProgress;
    gf_dev_t mGfDevice;
    gf_dev_info_t mDeviceInfo;
    gf_display_t mDisplay;
    gf_display_info_t mDisplayInfo;
    Int32 mLayerIndex;
    gf_format_t mFormat;
    Int32 mWidth;
    Int32 mHeight;
    gf_color_t mBackground;
    gf_context_t mContext;
    gf_surface_t mSurface;
    gf_surface_info_t mSurfaceInfo;
    T2K* mpScaler;
    bool mIsError;
    bool mIsBlocked;
    bool mInitialized;
    Int32 mHeadlineSize;
    Int32 mDeviceSize;
    Int32 mImageSize;
    Int32 mPhaseSize;
    Int32 mBarWidth;
    Int32 mBarHeight;
    Int32 mHeadlineTop;
    Int32 mDeviceDistance;
    Int32 mLineDistance;

public:
    CGraphicsInterface();
    virtual ~CGraphicsInterface();
    virtual bool init();
    virtual void redraw();
    virtual Int32 drawPicture(char const* pFileName);
    virtual void setDevice(char const* pText);
    virtual void setImage(char const* pText);
    virtual void setPhase(char const* pText);
    virtual void setMessage(char const* pText);
    virtual void setHeadline(char const* pText);
    virtual void setProgress(Int32 percent);
    virtual void setError(bool isError);
    virtual void setBlocked(bool isBlocked);

private:
    void drawProgressBar(Int32 x, Int32 y, Int32 width, Int32 height, UInt8 red, UInt8 green, UInt8 blue);
    void calculateLayout();
    gf_format_t chooseFormat(gf_layer_t layer);
    Int32 loadFont(gf_context_t context, char const* pFileName);
    Int32 drawString(char const* pText, Int32 x, Int32 y, T2K* pScaler, gf_context_t context, bool antiAlias,
        Int32 size, gf_color_t color);
    void drawText(Int32 x, Int32 y, Int32 size, UInt8 red, UInt8 green, UInt8 blue, char const* pText);
};

#endif
