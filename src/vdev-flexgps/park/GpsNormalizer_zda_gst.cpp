#include "navlibs.h"
#include "navlibs-util/parser.h"

extern const char s_080861a0[];

namespace Sensors {

void GpsNormalizer::parseZda(Parser *p)
{
    p->setDelims(s_080861a0);
    p->setSkip(0);
    p->skipToken();
    parseTime(15, p);
    m_data.m_zdaValid = 1;
    m_data.m_zda190 = p->longValue();
    m_data.m_zda194 = p->longValue();
}

void GpsNormalizer::parseGst(Parser *p)
{
    p->setDelims(s_080861a0);
    p->setSkip(0);
    p->skipToken();
    m_data.m_gstValid = 1;
    parseTime(3, p);
    p->skipToken();
    p->skipToken();
    p->skipToken();
    p->skipToken();
    m_data.m_gst180 = (int)p->floatValue();
    m_data.m_gst184 = (int)p->floatValue();
    m_data.m_gst188 = (int)p->floatValue();
}

}
