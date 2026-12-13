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

