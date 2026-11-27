/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SmsMapEntry {
    int key;
    int value;
};

int Sms_MapLookup(int key, const struct SmsMapEntry *map) __asm__("FUN_0815aac4");

int Sms_MapLookup(int key, const struct SmsMapEntry *map)
{
    int ret = 0;
    int i = 0;

    while (map[i].key != 0 && map[i].value != 0) {
        if (map[i].key == key) {
            ret = map[i].value;
            break;
        }
        i++;
    }
    return ret;
}
