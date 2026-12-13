void GpsNormalizer::parseSatellites(Parser *p)
{
    p->setDelims(",");
    p->m_skip = 0;
    p->skipToken();
    m_x200++;
    m_data.m_satCount = (short)p->longValue();
    if (m_data.m_satCount > 16)
        m_data.m_satCount = 16;
    for (int i = 0; i < m_data.m_satCount; i++) {
        m_data.m_prn[i] = p->longValue();
        m_data.m_elevation[i] = p->longValue();
        m_data.m_snr[i] = p->floatValue();
    }
    m_data.m_satValid = 1;
    setTime(13, 0);
}
