/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGMapStyleImageD1Ev=0x08c74f10 _ZN16CGMapStyleImages4loadEjP15CGMapStyleImage=0x08d1d448 _ZN16CGMapStyleImages4loadEjP15CGMapStyleImagePi=0x08d1d4e0 _ZN24CGMapStyleResourceParser4findEjP18CGMapStyleResource=0x08d1d9a4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGMapStyleImages.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceStyleImages __asm__("d_09d0cd80");

bool CGMapStyleImages::load(unsigned key, CGMapStyleImage *const image)
{
    CHBTrace trace(&traceStyleImages);
    CGMapStyleResource resource;
    bool isFound = false;
    find(key, &resource);
    if (resource.m_data && resource.m_type == 0) {
        isFound = true;
        *image = m_decoder.decode((const SGMapStyleImageData *)resource.m_data, -1);
    }
    return isFound;
}

bool CGMapStyleImages::load(unsigned key, CGMapStyleImage *image, int *format)
{
    CHBTrace trace(&traceStyleImages);
    CGMapStyleResource resource;
    bool isFound = false;
    find(key, &resource);
    if (resource.m_data && resource.m_type == 0) {
        const SGMapStyleImageData *data = (const SGMapStyleImageData *)resource.m_data;
        *format = data->m_format;
        *image = m_decoder.decode(data, -1);
        isFound = true;
    }
    return isFound;
}
