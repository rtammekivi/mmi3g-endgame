int CInLVM::initializeLVM()
{
    int ret = -1;
    lock(id());
    CValue list(rootObject()->member(0x203bb)->value(-1));
    char user[0x40];
    memset(user, 0, sizeof(user));
    rootObject()->member(0x2064d)->value(-1).get(0x40, user);
    unlock();
    if (list.type() == 9) {
        char *tok[32];
        memset(tok, 0, sizeof(tok));
        for (unsigned i = 0; i < (unsigned)list.toInt(); i++) {
            m18b0 = 1;
            CValue e = list.at(i);
            if (e.type() != 10) {
                debugErr("initializeLVM is not a buffer\n");
                ret = 0;
                break;
            }
            char *s = (char *)e.payload();
            if (split(s, tok, 32, "=,:@# ") != 2) {
                debugErr("initializeLVM wrong format %s\n", s);
                ret = 0;
                break;
            }
            snprintf(mdc, 0x7f, "MOUNT STORAGE DEVICE AS %s FROM %s TO %s/%s %s\n", tok[1], mVariant, tok[0], user);
            if (sendCommand(mdc) == 0)
                ret = 0;
            debugStd("initializeLVM %s@%s\n", tok[0], tok[1]);
            while (mf64 != 1)
                processInput();
        }
    } else {
        debugErr("initializeLVM is not an array\n");
    }
    m18b0 = 0;
    return ret;
}
