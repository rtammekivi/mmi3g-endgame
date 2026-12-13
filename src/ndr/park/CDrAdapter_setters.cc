void CSenProxy::SetDirection(int a, int b)
{
    SenCmd c;
    c.type = 4;
    c.pair = *(SenPair *)&a;
    Send(&c);
}

void CSenProxy::SetVec(float x, float y, float z)
{
    SenCmd c;
    c.type = 5;
    c.vec = *(SenVec *)&x;
    Send(&c);
}


void CDrAdapter::Log(int kind, const char *fmt, va_list ap)
{
    if (!multicoreActive())
        return;
    switch (kind) {
    case 0:
        multicoreOutput(97, 1, fmt, ap);
        break;
    case 1:
        multicoreOutput(50, 1, fmt, ap);
        break;
    case 2:
        multicoreOutput(50, 2, fmt, ap);
        break;
    case 3:
        multicoreOutput(50, 2, fmt, ap);
        break;
    case 4:
        multicoreOutput(50, 1, fmt, ap);
        break;
    case 5:
        multicoreOutput(50, 1, fmt, ap);
        break;
    case 6:
        multicoreOutput(50, 2, fmt, ap);
        break;
    }
}


void SenOdo::Reset()
{
    m0 = 0;
    m8 = 0;
    ma = 0;
    mc = 0;
    m10 = 0;
    m14[0] = 0.0f;
    m14[1] = 0.0f;
    m14[2] = 0.0f;
    m14[3] = 0.0f;
    m14[4] = 0.0f;
    m14[5] = 0.0f;
    m14[6] = 0.0f;
    m14[7] = 0.0f;
    m14[8] = 0.0f;
    m14[9] = 0.0f;
    m14[10] = 0.0f;
    m14[11] = 0.0f;
    m14[12] = 0.0f;
}
