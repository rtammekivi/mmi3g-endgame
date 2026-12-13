#include "navlibs.h"
#include "navlibs-util/parser.h"

namespace Sensors {

int GpsNormalizer::parseVersion(Parser *p, short *major, short *minor)
{
    if (!p->expect("GPSC "))
        return 0;
    p->setDelims(" \t\r\n");
    p->hex(4);
    *major = p->hex(2);
    *minor = p->hex(2);
    m_flags = 0x20;
    return 1;
}

}
