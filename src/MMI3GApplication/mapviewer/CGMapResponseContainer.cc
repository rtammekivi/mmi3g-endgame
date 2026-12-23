/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9CHBStringD1Ev=0x08077774 printf=0x08048fc4 _ZN13CGMapResponseC1Ev=0x08d21756 _ZN13CGMapResponseC1Eii=0x08d21744 _Z10hbListCopyI13CGMapResponseEvPT_PKS1_i=0x08d218cc _ZN7CHBListI13CGMapResponseEixEi=0x08d21894 _ZN7CHBListI13CGMapResponseE6resizeEiRKS0_=0x08d219d0 _ZN7CHBListI13CGMapResponseE6insertEiiPKS0_=0x08d21ab0 */
#include "CGMapView.h"

extern "C" int printf(const char *format, ...);
void hbErrorLog(int code, int level, const char *format, ...) __asm__("FUN_08082e60");
extern const char wrongResponseText[] __asm__("s_0983281c");
extern const char responseErrorFormat[] __asm__("s_09832830");
extern const char responseFile[] __asm__("s_09832854");
extern const char responseLineFormat[] __asm__("s_09832870");

template <> void hbListCopy(CGMapResponse *dst, const CGMapResponse *src, int n);
template <> CGMapResponse &CHBList<CGMapResponse>::operator[](int index);
template <> void CHBList<CGMapResponse>::resize(int count, const CGMapResponse &fill);

template void CHBList<CGMapResponse>::insert(int index, int n, const CGMapResponse *values);

void CGMapScrollControl::drawingFinished()
{
    if (m_idle)
        m_idle->flush();
    CGMapResponseContainer *idle = m_idle;
    m_idle = m_active;
    m_active = idle;
}

void CGMapResponseContainer::deliver(const CGMapResponse &response, CGMapResponseReceiver *receiver)
{
    receiver->select(response.m_client);
    switch (response.m_type) {
    case 1:
        receiver->drawn();
        break;
    case 2:
        receiver->cancelled();
        break;
    case 4:
        receiver->dragged();
        break;
    case 5:
        receiver->failed();
        break;
    default: {
        CHBString text;
        text.format(responseErrorFormat, responseFile, 81, wrongResponseText);
        hbErrorLog(0, 1, text.c_str());
        printf(responseLineFormat, text.c_str());
        break;
    }
    }
}

void CGMapResponseContainer::flush()
{
    int count = m_responses.count();
    for (int i = 0; i < count; i++)
        deliver(m_responses[i], m_receiver);
    m_responses.resize(0, CGMapResponse());
}

void CGMapResponseContainer::stop(int type)
{
    CHBList<CGMapResponse> &responses = m_responses;
    CGMapResponse response(m_receiver->client(), type);
    responses.insert(responses.count(), 1, &response);
}
