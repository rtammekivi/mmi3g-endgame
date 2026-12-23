/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 */
#include "CNavDataBuffer.h"

class CMostPayload {
public:
    virtual ~CMostPayload();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int assign(const void *data, int size);
};

class CNavExportable {
public:
    virtual ~CNavExportable();
    virtual void v2();
    virtual int write(CNavDataBuffer &buffer) const;
};

enum { PAYLOAD_HEADER_SIZE = 32 };

template <class T>
static inline CMostPayload &exportObject(CMostPayload &payload, const T &object, int size)
{
    CNavDataBuffer buffer(size);
    object.write(buffer);
    const char *data = buffer.data();
    int length = buffer.length();
    payload.assign(data, length);
    return payload;
}

class CNavTrackpointList {
public:
    virtual ~CNavTrackpointList();
    virtual void v2();
    virtual void v3();
    virtual int write(CNavDataBuffer &buffer) const;
    int count() const __asm__("FUN_08e300c8");
};

class CNavTrackpoint : public CNavExportable {
};

class CNavLinkName : public CNavExportable {
};

class CNavTripSegment : public CNavExportable {
};

class CNavTripRoute : public CNavExportable {
public:
    int count() const { return m_count; }

private:
    int m_4[273];
    int m_count;
};

class CNavSpeakerList : public CNavExportable {
public:
    int count() const __asm__("FUN_08e325fc");
};

class CNavSignPostList : public CNavExportable {
public:
    int count() const __asm__("FUN_08e33564");
};

class CNavTripOrder : public CNavExportable {
public:
    int count() const { return m_count; }

private:
    int m_count;
};

class CNavPosition : public CNavExportable {
};

class CNavMetricSystemList : public CNavExportable {
public:
    int count() const __asm__("FUN_08e38a58");
};

class CNavLocationDescription : public CNavExportable {
public:
    int count() const { return m_count; }

private:
    int m_4[1];
    int m_count;
};

class CNavSelectionOptionVector : public CNavExportable {
public:
    int count() const { return m_count; }

private:
    int m_count;
};

class CNavLanguageList : public CNavExportable {
public:
    int count() const __asm__("FUN_08e3b7b8");
};

class CNavLanguageCode : public CNavExportable {
};

class CNavDeviationInfo : public CNavExportable {
public:
    int count() const { return m_count; }

private:
    int m_count;
};

class CNavGpsTime : public CNavExportable {
};

class CNavTripChangeList : public CNavExportable {
public:
    int count() const __asm__("FUN_08e3cf6c");
};

class CNavDeviationRequest : public CNavExportable {
public:
    int count() const __asm__("FUN_08e3e0ac");
};

class CNavDateTime : public CNavExportable {
};

class CNavContainer {
public:
    virtual ~CNavContainer();
    virtual void v2();
    virtual void v3();
    virtual int write(CNavDataBuffer &buffer) const;
    int count() const __asm__("FUN_08e3edd4");
};

class CNavCharacterSetList : public CNavExportable {
public:
    int count() const __asm__("FUN_08e3f3b0");
};

CMostPayload &operator<<(CMostPayload &payload, const CNavTrackpointList &object) __asm__("FUN_08e300e0");
CMostPayload &operator<<(CMostPayload &payload, const CNavTrackpoint &object) __asm__("FUN_08e30fa4");
CMostPayload &operator<<(CMostPayload &payload, const CNavLinkName &object) __asm__("FUN_08e314f0");
CMostPayload &operator<<(CMostPayload &payload, const CNavTripSegment &object) __asm__("FUN_08e31a18");
CMostPayload &operator<<(CMostPayload &payload, const CNavTripRoute &object) __asm__("FUN_08e31e68");
CMostPayload &operator<<(CMostPayload &payload, const CNavSpeakerList &object) __asm__("FUN_08e3260c");
CMostPayload &operator<<(CMostPayload &payload, const CNavSignPostList &object) __asm__("FUN_08e33574");
CMostPayload &operator<<(CMostPayload &payload, const CNavTripOrder &object) __asm__("FUN_08e34738");
CMostPayload &operator<<(CMostPayload &payload, const CNavPosition &object) __asm__("FUN_08e38830");
CMostPayload &operator<<(CMostPayload &payload, const CNavMetricSystemList &object) __asm__("FUN_08e38a68");
CMostPayload &operator<<(CMostPayload &payload, const CNavLocationDescription &object) __asm__("FUN_08e3a5b4");
CMostPayload &operator<<(CMostPayload &payload, const CNavSelectionOptionVector &object) __asm__("FUN_08e3b1d0");
CMostPayload &operator<<(CMostPayload &payload, const CNavLanguageList &object) __asm__("FUN_08e3b7c8");
CMostPayload &operator<<(CMostPayload &payload, const CNavLanguageCode &object) __asm__("FUN_08e3c1b0");
CMostPayload &operator<<(CMostPayload &payload, const CNavDeviationInfo &object) __asm__("FUN_08e3c6f8");
CMostPayload &operator<<(CMostPayload &payload, const CNavGpsTime &object) __asm__("FUN_08e3cc2c");
CMostPayload &operator<<(CMostPayload &payload, const CNavTripChangeList &object) __asm__("FUN_08e3d0d8");
CMostPayload &operator<<(CMostPayload &payload, const CNavDeviationRequest &object) __asm__("FUN_08e3e3e0");
CMostPayload &operator<<(CMostPayload &payload, const CNavDateTime &object) __asm__("FUN_08e3eaf8");
CMostPayload &operator<<(CMostPayload &payload, const CNavContainer &object) __asm__("FUN_08e3f14c");
CMostPayload &operator<<(CMostPayload &payload, const CNavCharacterSetList &object) __asm__("FUN_08e3f3c0");

CMostPayload &operator<<(CMostPayload &payload, const CNavTrackpointList &object)
{
    return exportObject(payload, object, object.count() * 32 + PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavTrackpoint &object)
{
    return exportObject(payload, object, 2 * PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavLinkName &object)
{
    return exportObject(payload, object, PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavTripSegment &object)
{
    return exportObject(payload, object, PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavTripRoute &object)
{
    return exportObject(payload, object, object.count() * 32 + PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavSpeakerList &object)
{
    return exportObject(payload, object, object.count() * 20 + PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavSignPostList &object)
{
    return exportObject(payload, object, object.count() * 36 + PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavTripOrder &object)
{
    return exportObject(payload, object, object.count() * 2 + PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavPosition &object)
{
    return exportObject(payload, object, PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavMetricSystemList &object)
{
    return exportObject(payload, object, object.count() + PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavLocationDescription &object)
{
    return exportObject(payload, object, object.count() * 32 + PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavSelectionOptionVector &object)
{
    return exportObject(payload, object, object.count() * 4 + PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavLanguageList &object)
{
    return exportObject(payload, object, object.count() * 32 + PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavLanguageCode &object)
{
    return exportObject(payload, object, PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavDeviationInfo &object)
{
    return exportObject(payload, object, object.count() + PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavGpsTime &object)
{
    return exportObject(payload, object, PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavTripChangeList &object)
{
    return exportObject(payload, object, object.count() * 12 + 16);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavDeviationRequest &object)
{
    return exportObject(payload, object, object.count() * 32 + PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavDateTime &object)
{
    return exportObject(payload, object, PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavContainer &object)
{
    return exportObject(payload, object, object.count() + PAYLOAD_HEADER_SIZE);
}

CMostPayload &operator<<(CMostPayload &payload, const CNavCharacterSetList &object)
{
    return exportObject(payload, object, object.count() + PAYLOAD_HEADER_SIZE);
}
