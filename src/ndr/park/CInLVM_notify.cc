void CInLVM::notify(CIOSObject *src, int arg)
{
    char cmd[0x80];
    char *tok[32];
    memset(cmd, 0, sizeof(cmd));
    int r = sem_post(&mSem);
    if (r != 0)
        debugErr("CInLVM::onNotify() error (%s)\n", strerror(r));
    int key = arg;
    if (key == -1)
        key = src->id();
    switch (key) {
    case 0x2066f: {
        if (src->value(-1).type() != 10)
            return;
        const char *s = (const char *)src->value(-1).payload();
        strncpy(cmd, s, 127);
        cmd[127] = 0;
        break;
    }
    case 0x203b6: {
        if (src->value(-1).type() != 10)
            return;
        char *s = (char *)src->value(-1).payload();
        memset(tok, 0, sizeof(tok));
        int n = split(s, tok, 32, "=,:@# ");
        if (n == 1)
            strnicmp(tok[0], "connect", 8);
        if (n == 2 && strnicmp(tok[0], "init", 5) == 0)
            snprintf(cmd, 127, "INITIALISE STORAGE DEVICE %s\n", tok[1]);
        if (n == 4) {
            if (strnicmp(tok[0], "activate", 9) == 0) {
                snprintf(cmd, 127, "ACTIVATE PACKAGE %s ON STORAGE DEVICE %s AT %s\n", tok[1], tok[3], mVersion);
            } else if (strnicmp(tok[0], "deactivate", 11) == 0) {
                snprintf(cmd, 127, "DEACTIVATE PACKAGE %s ON STORAGE DEVICE %s AT %s\n", tok[1], tok[3], mVersion);
            } else if (strnicmp(tok[0], "remove", 7) == 0) {
                snprintf(cmd, 127, "REMOVE PACKAGE %s FROM STORAGE DEVICE %s\n", tok[1], tok[3]);
            } else if (strnicmp(tok[0], "quickcheck", 11) == 0) {
                snprintf(cmd, 127, "EXECUTE QUICK CHECK OF PACKAGE %s ON STORAGE DEVICE %s\n", tok[1], tok[3]);
            } else {
                debugErr("CInLVM unsupported action %s!\n", tok[0]);
                return;
            }
        }
        if (n == 5) {
            if (strnicmp(tok[0], "install", 8) == 0) {
                snprintf(cmd, 127, "INSTALL PACKAGE %s FROM STORAGE DEVICE %s TO STORAGE DEVICE %s\n", tok[1], tok[3],
                         tok[4]);
            } else {
                debugErr("CInLVM unsupported action %s!\n", tok[0]);
                return;
            }
        }
        if (n == 7) {
            if (strnicmp(tok[0], "replace", 8) == 0) {
                snprintf(cmd, 127, "REPLACE PACKAGE %s ON STORAGE DEVICE %s WITH PACKAGE %s ON STORAGE DEVICE %s\n",
                         tok[4], tok[6], tok[1], tok[3]);
            } else {
                debugErr("CInLVM unsupported action %s!\n", tok[0]);
                return;
            }
        }
        break;
    }
    case 0x203b7: {
        if (src->value(-1).type() != 10)
            return;
        char *s = (char *)src->value(-1).payload();
        memset(tok, 0, sizeof(tok));
        if (split(s, tok, 32, "=,:@# ") != 3)
            return;
        if (strnicmp(tok[0], "mount", 6) == 0) {
            snprintf(cmd, 127, "MOUNT STORAGE DEVICE AS %s FROM %s TO %s/%s LINK READ ONLY\n", tok[1], tok[2],
                     mVariant, tok[1]);
        } else if (strnicmp(tok[0], "unmount", 8) == 0) {
            snprintf(cmd, 127, "DISMOUNT STORAGE DEVICE %s\n", tok[1]);
        } else {
            debugErr("CInLVM unsupported action %s!\n", tok[0]);
            return;
        }
        break;
    }
    default:
        return;
    }
    queueCommand(cmd);
}
