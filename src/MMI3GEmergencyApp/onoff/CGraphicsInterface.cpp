#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "framework/core/trace/CHBTraceScope.hpp"
#include "onoff/CGraphicsInterface.hpp"

TRACE_SCOPE_DEF(project_devctrl_swdl_CGraphicsInterface_info);

CGraphicsInterface::CGraphicsInterface()
    : mProgress(-1), mIsError(false), mIsBlocked(false), mInitialized(false), mHeadlineSize(22),
      mDeviceSize(20), mImageSize(18), mPhaseSize(16), mBarWidth(370), mBarHeight(30), mHeadlineTop(10),
      mDeviceDistance(40), mLineDistance(30)
{
    mImage[0] = 0;
    mPhase[0] = 0;
    mMessage[0] = 0;
    mDevice[0] = 0;
    mHeadline[0] = 0;
}

CGraphicsInterface::~CGraphicsInterface()
{
}

void CGraphicsInterface::setError(bool isError)
{
    mIsError = isError;
}

void CGraphicsInterface::setBlocked(bool isBlocked)
{
    mIsBlocked = isBlocked;
}

void CGraphicsInterface::drawProgressBar(Int32 x, Int32 y, Int32 width, Int32 height, UInt8 red, UInt8 green,
    UInt8 blue)
{
    TRACE_SCOPE(project_devctrl_swdl_CGraphicsInterface_info);
    gf_color_t color = red << 16 + green << 8 + blue;
    if (mProgress < 0)
    {
        mProgress = 0;
    }
    if (mProgress > 100)
    {
        mProgress = 100;
    }
    Int32 barWidth = width * mProgress / 100;
    if (gf_context_set_surface(mContext, mSurface) == -1)
    {
        printf("gf_context_set_surface failed\n");
        return;
    }
    gf_draw_begin(mContext);
    gf_context_set_fgcolor(mContext, color);
    gf_draw_rect(mContext, x, y, x + barWidth, y + height);
    gf_draw_flush(mContext);
    gf_draw_end(mContext);
}

void CGraphicsInterface::setProgress(Int32 percent)
{
    if (mProgress != percent)
    {
        mProgress = percent;
        redraw();
    }
}

void CGraphicsInterface::calculateLayout()
{
    mHeadlineSize = mHeight * 22 / 400;
    mDeviceSize = mHeight * 20 / 400;
    mImageSize = mHeight * 18 / 400;
    mPhaseSize = mHeight * 16 / 400;
    mBarWidth = mWidth * 370 / 800;
    mBarHeight = mHeight * 30 / 400;
    mHeadlineTop = mHeight * 10 / 400;
    mDeviceDistance = mHeight * 40 / 400;
    mLineDistance = mHeight * 30 / 400;
}

void CGraphicsInterface::setDevice(char const* pText)
{
    UInt32 i;
    for (i = 0; i < strlen(pText); ++i)
    {
        mDevice[i] = pText[i];
    }
    mDevice[i] = 0;
}

void CGraphicsInterface::setImage(char const* pText)
{
    UInt32 i;
    for (i = 0; i < strlen(pText); ++i)
    {
        mImage[i] = pText[i];
    }
    mImage[i] = 0;
}

void CGraphicsInterface::setPhase(char const* pText)
{
    UInt32 i;
    for (i = 0; i < strlen(pText); ++i)
    {
        mPhase[i] = pText[i];
    }
    mPhase[i] = 0;
}

void CGraphicsInterface::setMessage(char const* pText)
{
    UInt32 i;
    for (i = 0; i < strlen(pText); ++i)
    {
        mMessage[i] = pText[i];
    }
    mMessage[i] = 0;
}

void CGraphicsInterface::setHeadline(char const* pText)
{
    UInt32 i;
    for (i = 0; i < strlen(pText); ++i)
    {
        mHeadline[i] = pText[i];
    }
    mHeadline[i] = 0;
}

gf_format_t CGraphicsInterface::chooseFormat(gf_layer_t layer)
{
    int requirements[] = {1, -1, 2, 1, 3, 1, 4, 1, 0};
    gf_format_t format;
    if (gf_layer_choose_format(layer, &format, 1, requirements) == 0)
    {
        return 0;
    }
    return format;
}

Int32 CGraphicsInterface::loadFont(gf_context_t, char const* pFileName)
{
    tsiMemObject* pMemory = 0;
    sfntClass* pFont = 0;
    int error = 0;
    pMemory = tsi_NewMemhandler(&error);
    if (error != 0)
    {
        return -1;
    }
    FILE* pFile = fopen(pFileName, "r");
    if (pFile == 0)
    {
        printf("Unable to open font: %s\n", pFileName);
        return -1;
    }
    if (fseek(pFile, 0, SEEK_END) != 0)
    {
        fclose(pFile);
        return -1;
    }
    UInt32 size = ftell(pFile);
    unsigned char* pData = static_cast<unsigned char*>(calloc(size, 1));
    fseek(pFile, 0, SEEK_SET);
    fread(pData, 1, size, pFile);
    fclose(pFile);
    InputStream* pStream = New_InputStream3(pMemory, pData, size, &error);
    if (error != 0)
    {
        return -1;
    }
    int fontType = FF_FontTypeFromStream(pStream, &error);
    if (error != 0)
    {
        return -1;
    }
    if (fontType == -1)
    {
        Delete_InputStream(pStream, &error);
        if (error == 0)
        {
            tsi_DeleteMemhandler(pMemory);
        }
        return -1;
    }
    pFont = FF_New_sfntClass(pMemory, fontType, 0, pStream, 0, 0, &error);
    if (error != 0)
    {
        return -1;
    }
    mpScaler = NewT2K(*reinterpret_cast<tsiMemObject**>(reinterpret_cast<char*>(pFont) + 0xe8), pFont, &error);
    if (error != 0)
    {
        return -1;
    }
    mpScaler->font->preferedPlatformID = 3;
    mpScaler->font->preferedPlatformSpecificID = 0;
    return 0;
}

bool CGraphicsInterface::init()
{
    TRACE_SCOPE(project_devctrl_swdl_CGraphicsInterface_info);
    localTraceServerScope.sendFormattedMessage("\nCGraphicsInterface::init()\n");
    mLayerIndex = -1;
    mProgress = 0;
    int result = gf_dev_attach(&mGfDevice, 0, &mDeviceInfo);
    if (result != 0)
    {
        printf("gf_dev_attach() failed with %d\n", result);
        return false;
    }
    printf("Number of displays: %d\n", mDeviceInfo.ndisplays);
    if (gf_display_attach(&mDisplay, mGfDevice, 0, &mDisplayInfo) == -1)
    {
        printf("Display attach failed\n");
        gf_dev_detach(mGfDevice);
        return false;
    }
    printf("Number of layers: %d\n", mDisplayInfo.nlayers);
    if (mLayerIndex == -1)
    {
        mLayerIndex = mDisplayInfo.main_layer_index;
    }
    gf_layer_t layer;
    if (gf_layer_attach(&layer, mDisplay, mLayerIndex, 0) == -1)
    {
        printf("Attach to layer %d failed\n", mLayerIndex);
        gf_dev_detach(mGfDevice);
        return false;
    }
    mWidth = mDisplayInfo.xres;
    mHeight = mDisplayInfo.yres;
    mFormat = chooseFormat(layer);
    if (gf_surface_create_layer(&mSurface, &layer, 1, 0, mWidth, mHeight, mFormat, 0, 4) == -1)
    {
        printf("Surface create failed\n");
        gf_layer_detach(layer);
        gf_dev_detach(mGfDevice);
        return false;
    }
    if (gf_context_create(&mContext) == -1)
    {
        printf("gf_context_create failed\n");
        return false;
    }
    if (gf_context_set_surface(mContext, mSurface) == -1)
    {
        printf("gf_context_set_surface failed\n");
        return false;
    }
    mBackground = 0xffa6a6;
    gf_draw_begin(mContext);
    gf_context_set_bgcolor(mContext, mBackground);
    gf_context_set_fgcolor(mContext, mBackground);
    gf_draw_rect(mContext, 0, 0, mWidth, mHeight);
    gf_draw_flush(mContext);
    gf_draw_end(mContext);
    gf_layer_set_surfaces(layer, &mSurface, 1);
    gf_layer_update(layer, 0);
    gf_surface_get_info(mSurface, &mSurfaceInfo);
    loadFont(mContext, "/proc/boot/ZURCHE.ttf");
    mInitialized = true;
    printf("Graphics init was successfull: DisplaySize is %dx %d\n", mWidth, mHeight);
    calculateLayout();
    return true;
}

Int32 CGraphicsInterface::drawString(char const* pText, Int32 x, Int32 y, T2K* pScaler, gf_context_t context,
    bool antiAlias, Int32 size, gf_color_t color)
{
    TRACE_SCOPE(project_devctrl_swdl_CGraphicsInterface_info);
    Int32 ascender;
    UInt32 i;
    Int32 position = 0;
    bool isFirst = true;
    T2K_TRANS_MATRIX matrix;
    struct
    {
        gf_point_t point;
        gf_alpha_t alpha;
    } area;
    int error = 0;
    matrix.t00 = size << 16;
    matrix.t01 = 0;
    matrix.t10 = 0;
    matrix.t11 = size << 16;
    T2K_NewTransformation(pScaler, 1, 96, 96, &matrix, 1, &error);
    if (error != 0)
    {
        return -1;
    }
    ascender = pScaler->yAscender;
    gf_surface_t surface;
    if (gf_surface_attach(&surface, mGfDevice, 0, 0, 0, 8, 0, 0, 0) != 0)
    {
        return -1;
    }
    for (i = 0; i < strlen(pText); ++i)
    {
        UInt32 glyph = 0;
        UInt32 character = pText[i];
        if (character != 0)
        {
            glyph = T2K_GetGlyphIndex(pScaler, character, &error);
        }
        if (error != 0)
        {
            return -1;
        }
        if (character != 0 && glyph == 0)
        {
            return -1;
        }
        pScaler->enableSbits = 1;
        if (!antiAlias)
        {
            T2K_RenderGlyph(pScaler, character, 0, 0, 0, 0x82, &error);
        }
        else
        {
            T2K_RenderGlyph(pScaler, character, 0, 0, 3, 2, &error);
        }
        if (error != 0)
        {
            return -1;
        }
        localTraceServerScope.sendFormattedMessage("Metric Information: character = %c\n", character);
        localTraceServerScope.sendFormattedMessage("\tLeft Bearing: %ld\n", pScaler->fLeft26Dot6 >> 6);
        localTraceServerScope.sendFormattedMessage("\tAdvance: %ld\n", pScaler->xAdvanceWidth16Dot16 >> 16);
        Int32 bearing;
        if (isFirst)
        {
            isFirst = false;
            if (pScaler->fLeft26Dot6 < 0)
            {
                position += pScaler->fLeft26Dot6 << 10;
            }
            bearing = 0;
        }
        else
        {
            bearing = pScaler->fLeft26Dot6 < 0 ? pScaler->fLeft26Dot6 << 10 : 0;
        }
        unsigned char* pBitmap;
        if (pScaler->baseARGB != 0)
        {
            pBitmap = pScaler->baseARGB;
        }
        else
        {
            pBitmap = pScaler->baseAddr;
        }
        if (pBitmap != 0)
        {
            Int32 stride = pScaler->rowBytes;
            Int32 left = (static_cast<UInt32>(position + bearing + 0x8000) >> 16);
            Int32 top = (static_cast<UInt32>(ascender + 0x8000) >> 16) - (pScaler->fTop26Dot6 >> 6);
            area.point.x = left + x;
            area.point.y = top + y;
            if (gf_draw_begin(context) != -1)
            {
                gf_context_set_fgcolor(context, color);
                if (!antiAlias)
                {
                    gf_draw_bitmap(context, pBitmap, stride, 0, area.point.x, area.point.y, pScaler->width, pScaler->height, 0);
                }
                else
                {
                    if (gf_surface_reattach(surface, pScaler->width, pScaler->height, pScaler->width, 0, pBitmap, 0) == 0)
                    {
                        area.alpha.mode = 0x80102;
                        area.alpha.map = surface;
                        area.alpha.reserved[0] = 0;
                        area.alpha.reserved[1] = 0;
                        gf_context_set_alpha(context, &area.alpha);
                        gf_draw_rect(context, area.point.x, area.point.y, area.point.x + pScaler->width - 1,
                            area.point.y + pScaler->height - 1);
                    }
                }
                gf_draw_flush(context);
                gf_draw_end(context);
            }
        }
        position += pScaler->xAdvanceWidth16Dot16;
        T2K_PurgeMemory(pScaler, 1, &error);
        if (error != 0)
        {
            return -1;
        }
    }
    T2K_PurgeMemory(pScaler, 1, &error);
    if (error != 0)
    {
        return -1;
    }
    return 0;
}

void CGraphicsInterface::drawText(Int32 x, Int32 y, Int32 size, UInt8 red, UInt8 green, UInt8 blue, char const* pText)
{
    TRACE_SCOPE(project_devctrl_swdl_CGraphicsInterface_info);
    gf_color_t color = red << 16 + green << 8 + blue;
    if (gf_context_set_surface(mContext, mSurface) == -1)
    {
        localTraceServerScope.sendFormattedMessage("gf_context_set_surface failed\n");
        return;
    }
    if (drawString(pText, x, y, mpScaler, mContext, true, size, color) == -1)
    {
        localTraceServerScope.sendFormattedMessage("Unable to draw alpha string\n");
    }
    else
    {
        localTraceServerScope.sendFormattedMessage("drawstring %s, x=%d,y=%d, size=%ld\n", pText, x, y, size);
    }
}

void CGraphicsInterface::redraw()
{
    if (mInitialized)
    {
        gf_context_disable_alpha(mContext);
        gf_draw_begin(mContext);
        if (mIsError)
        {
            gf_context_set_fgcolor(mContext, 0xa00000);
        }
        else if (mIsBlocked)
        {
            gf_context_set_fgcolor(mContext, 0xa0a000);
        }
        else
        {
            gf_context_set_fgcolor(mContext, 0xa000);
        }
        gf_draw_rect(mContext, 0, 0, mWidth, mHeight);
        gf_draw_flush(mContext);
        gf_draw_end(mContext);
        if (mProgress > 0)
        {
            drawProgressBar(15, mHeadlineTop + mDeviceDistance + mLineDistance * 4, mBarWidth, mBarHeight, 0, 0, 31);
        }
        drawText(15, mHeadlineTop, mHeadlineSize, 0, 0, 31, mHeadline);
        if (mIsError)
        {
            drawText(15, mHeadlineTop + mDeviceDistance, mDeviceSize, 0, 160, 0, mDevice);
            drawText(15, mHeadlineTop + mDeviceDistance + mLineDistance, mImageSize, 0, 160, 0, mImage);
            drawText(15, mHeadlineTop + mDeviceDistance + mLineDistance * 2, mPhaseSize, 0, 160, 0, mPhase);
            drawText(15, mHeadlineTop + mDeviceDistance + mLineDistance * 3, mPhaseSize, 0, 160, 0, mMessage);
        }
        else
        {
            drawText(15, mHeadlineTop + mDeviceDistance, mDeviceSize, 160, 0, 0, mDevice);
            drawText(15, mHeadlineTop + mDeviceDistance + mLineDistance, mImageSize, 160, 0, 0, mImage);
            drawText(15, mHeadlineTop + mDeviceDistance + mLineDistance * 2, mPhaseSize, 160, 0, 0, mPhase);
            drawText(15, mHeadlineTop + mDeviceDistance + mLineDistance * 3, mPhaseSize, 160, 0, 0, mMessage);
        }
    }
}

Int32 CGraphicsInterface::drawPicture(char const* pFileName)
{
    Int32 result = 0;
    TRACE_SCOPE(project_devctrl_swdl_CGraphicsInterface_info);
    if (!mInitialized)
    {
        return -1;
    }
    if (pFileName == 0)
    {
        return -1;
    }
    char* pData = static_cast<char*>(malloc(mWidth * mHeight * 2));
    localTraceServerScope.sendFormattedMessage("PCM_Bootscreen --> Loading %s as background\n", pFileName);
    FILE* pFile = fopen(pFileName, "rb");
    if (pFile == 0)
    {
        printf("file open failed\n");
        free(pData);
        return -1;
    }
    fread(pData, 1, 4, pFile);
    if (pData[3] != 'P')
    {
        result = -1;
    }
    if (pData[2] != 'C')
    {
        result = -1;
    }
    if (pData[1] != 'M')
    {
        result = -1;
    }
    if (pData[0] != 'B')
    {
        result = -1;
    }
    if (result == -1)
    {
        fclose(pFile);
        free(pData);
        printf("file in filesystem has not right header\n");
        return -1;
    }
    fread(pData, 1, mWidth * mHeight * 2, pFile);
    fclose(pFile);
    if (gf_context_set_surface(mContext, mSurface) == -1)
    {
        printf("gf_context_set_surface failed\n");
        free(pData);
        return -1;
    }
    gf_draw_begin(mContext);
    localTraceServerScope.sendFormattedMessage("gf_context_get_surface_info x: %u y: %u vaddr: %p srtride: %u: \n",
        mHeight, mWidth, mSurfaceInfo.vaddr, mSurfaceInfo.stride);
    char* pLine = pData;
    for (Int32 y = 0; y < mHeight; ++y)
    {
        memcpy(mSurfaceInfo.vaddr + y * mSurfaceInfo.stride, pLine, mWidth * 2);
        pLine += mWidth * 2;
    }
    gf_draw_finish(mContext);
    gf_draw_flush(mContext);
    gf_draw_end(mContext);
    free(pData);
    return 0;
}
