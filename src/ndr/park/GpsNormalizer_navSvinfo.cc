/* asmtree-syms: _ZN12UbxNavSVINFOD1Ev=0x0807fd54 (move it here from UbxMessage.cc) */
void GpsNormalizer::navSvinfo(const UbxFrame *f)
{
    short ok = 1;
    int q;
    UbxNavSVINFO msg(f->payload, f->len);
    setTime(21, getLong(msg.m_data));
    m_data.m_satValid = ok;
    m_data.m_resValid = ok;
    m_data.m_x2a = 0;
    m_data.m_resMax = 0;
    m_data.m_resMode = 0;
    m_data.m_satCount = 0;
    m_data.m_x2c = 0;
    m_data.m_satQ3 = 0;
    m_data.m_satQ4 = 0;
    m_data.m_satQ5 = 0;
    m_data.m_satQ7 = 0;
    for (int i = 0; i < msg.m_data[4]; i++) {
        if (i > 15)
            break;
        m_data.m_x8a[i] = msg.m_data[12 * i + 13];
        m_data.m_xaa[i] = getU16(msg.m_data + 12 * i + 14);
        m_data.m_elevation[i] = msg.m_data[12 * i + 12];
        m_data.m_used[i] = msg.m_data[12 * i + 10];
        m_data.m_prn[i] = msg.m_data[12 * i + 9];
        m_data.m_residual[i] = msg.prRes(i);
        if (m_data.m_x8a[i] > 90 || m_data.m_x8a[i] < 0 || m_data.m_xaa[i] > 359 || m_data.m_xaa[i] < 0)
            m_data.m_used[i] |= 0x80;
        q = msg.m_data[12 * i + 11];
        if (q > 0)
            m_data.m_x2a++;
        q = msg.m_data[12 * i + 11];
        if (q > 2)
            m_data.m_satQ3++;
        q = msg.m_data[12 * i + 11];
        if (q > 3)
            m_data.m_satQ4++;
        q = msg.m_data[12 * i + 11];
        if (q > 4)
            m_data.m_satQ5++;
        q = msg.m_data[12 * i + 11];
        if (q == 7)
            m_data.m_satQ7++;
        if (m_data.m_used[i] & 1) {
            if (m_data.m_used[i] & 8) {
                if (labs(m_data.m_residual[i]) > m_data.m_resMax)
                    m_data.m_resMax = labs(m_data.m_residual[i]);
                m_data.m_resMode += labs(m_data.m_residual[i]);
            }
            m_data.m_x2c++;
        }
        m_data.m_satCount++;
    }
    if (m_data.m_x2c != 0)
        m_data.m_resMode /= m_data.m_x2c;
    m_flags |= 32;
}
