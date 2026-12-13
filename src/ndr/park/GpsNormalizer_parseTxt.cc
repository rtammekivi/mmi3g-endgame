void GpsNormalizer::parseTxt(Parser *p)
{
    p->setDelims(" \t,:");
    p->skipToken();
    p->skipToken();
    p->skipToken();
    p->skipToken();
    if (p->expect("ROM CORE") || p->expect("EXT CORE")) {
        m_version = (int)(p->floatValue() * 100.0f + 0.5f);
        if (m_type == 0 && m_version < 4.0)
            m_type = 4;
        return;
    }
    if (p->expect("ANTARIS") && p->expect("ATR062")) {
        char c = p->getChar();
        if (c == '0')
            m_type = 4;
        else if (c == 'x')
            m_type = 5;
        else
            m_type = 0;
        m_version = 0;
        m_quality = 0;
        m_prevQuality = 0;
        m_flags = 0;
        return;
    }
    if (!p->expect("ANTSTATUS"))
        return;
    if (p->expect("=OK"))
        m_data.m_status = 1;
    else if (p->expect("=OPEN"))
        m_data.m_status = 2;
    else if (p->expect("=SHORT"))
        m_data.m_status = 3;
    else
        m_data.m_status = 0;
}
