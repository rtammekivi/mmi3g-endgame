int hgEvalBinary(int op, int a, int b)
{
    switch (op) {
    case 19:
        return a + b;
    case 20:
        return a - b;
    case 21:
        return a * b;
    case 22:
        return a / b;
    case 23:
        return a & b;
    case 24:
        return a | b;
    case 25:
        return a ^ b;
    case 26:
        return a << b;
    case 27:
        return (unsigned)a >> b;
    case 28:
        return a >> b;
    case 29:
        return a != 0 && b != 0;
    case 30:
        return a != 0 || b != 0;
    case 31:
        return a < b;
    case 32:
        return a <= b;
    case 33:
        return a > b;
    case 34:
        return a >= b;
    case 35:
        return a == b;
    case 36:
        return a != b;
    }
    return 0;
}
