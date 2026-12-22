/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBRequestProxy.h"
#include "CHBString.h"

class CMmeRipParams {
public:
    void setMode(const int &mode) { m_mode = mode; }
    void setPath(const CHBString &path) { m_path = path; }
    void setFormat(const int &format) { m_format = format; }
    void setMedium(const long long &medium) { m_medium = medium; }
    void setStart(const int &start) { m_start = start; }
    void setLength(const int &length) { m_length = length; }

private:
    char m_0[48];
    int m_mode;
    CHBString m_path;
    char m_56[28];
    int m_format;
    long long m_medium;
    int m_start;
    int m_length;
};

struct CMmeRipRequest : public CHBRequestMessage {
    CMmeRipParams m_params;
};

class CSGMmeRipProxy : public CHBRequestProxy {
public:
    void setPath(const CHBString &path, const int &mode) __asm__("FUN_0845c00c");
    void ripMedium(const long long &medium, int start, const int &length, const int &format) __asm__("FUN_0845c28c");

private:
    CMmeRipRequest *newRequest(int code) __asm__("FUN_0845be3c");
};

void CSGMmeRipProxy::setPath(const CHBString &path, const int &mode)
{
    CMmeRipRequest *request = newRequest(2);
    CMmeRipParams &params = request->m_params;
    params.setPath(path);
    params.setMode(mode);
    post(request);
}

void CSGMmeRipProxy::ripMedium(const long long &medium, int start, const int &length, const int &format)
{
    CMmeRipRequest *request = newRequest(15);
    CMmeRipParams &params = request->m_params;
    params.setMedium(medium);
    params.setStart(start);
    params.setLength(length);
    params.setFormat(format);
    post(request);
}
