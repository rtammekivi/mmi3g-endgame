/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int dproto_Lookup(char *s, int n) __asm__("FUN_080af0b4");
int dproto_TrimLen(const char *s, int len) __asm__("FUN_080af114");

int dproto_SplitLine(char *data, int len, int *type, char **name, int *nameLen, char **value, int *valueLen, char **rest, int *restLen) __asm__("FUN_080af14c");

int dproto_SplitLine(char *data, int len, int *type, char **name, int *nameLen, char **value, int *valueLen, char **rest, int *restLen)
{
    int i;

    if (type == 0 || name == 0 || nameLen == 0 || rest == 0 || restLen == 0)
        return -2;
    if (data == 0) {
        *rest = 0;
        *restLen = 0;
        return -1;
    }
    *nameLen = 0;
    *name = data;
    *value = 0;
    *valueLen = 0;
    *rest = data;
    *restLen = len;
    for (i = 0; len > i; i++) {
        switch (data[i]) {
        case ' ':
        case '\t':
            if (*nameLen > 0)
                (*nameLen)++;
            else
                (*name)++;
            break;
        case ':':
        case ';':
            *rest = data + i;
            *restLen = len - i;
            *nameLen = dproto_TrimLen(*name, *nameLen);
            *type = dproto_Lookup(*name, *nameLen);
            return 0;
        case '=':
        case '/':
            if (len > i + 1)
                *value = data + i + 1;
            *nameLen = dproto_TrimLen(*name, *nameLen);
            *type = dproto_Lookup(*name, *nameLen);
            break;
        default:
            (*nameLen)++;
            break;
        }
        if (data[i] == '=') {
            if (*type != 7)
                break;
            *name = data + i + 1;
            *type = -1;
            *nameLen = 0;
        }
        if (data[i] == '/')
            break;
    }
    if (data[i] != '=' && data[i] != '/')
        return -1;
    while (len > ++i) {
        switch (data[i]) {
        case ' ':
        case '\t':
            if (*valueLen > 0)
                (*valueLen)++;
            else
                (*value)++;
            break;
        case ':':
        case ';':
            *rest = data + i;
            *restLen = len - i;
            *valueLen = dproto_TrimLen(*value, *valueLen);
            return 0;
        default:
            (*valueLen)++;
            break;
        }
    }
    return -1;
}
