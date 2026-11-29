/* asmtree-cflags: -gcc=2.95 -O1 -fno-function-cse */
extern const char msg_wms_player[] __asm__("s_0820274c");
char *strstr(const char *s, const char *n);
int access(const char *path, int mode);

int mss_avrcp_enabled(void)
{
    return access("/HBpersistence/a2dp_avrcp", 0) == 0 && access("/mnt/efs-system/usr/sbin/iofs-mediabt.so", 0) == 0;
}

int mss_bluetooth_probe(void *mss, char **path, int **storagetype)
{
    int r;

    if (strstr(*path, msg_wms_player) == 0 || mss_avrcp_enabled())
        r = 0;
    else {
        **storagetype = 12;
        r = 80;
    }
    return r;
}
