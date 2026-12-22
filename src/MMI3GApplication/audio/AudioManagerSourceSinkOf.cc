/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

int asMapSourceSink(const int &logical, int &source, int &sink) __asm__("FUN_08381e10");

class AudioManager {
public:
    int sourceSinkOf(const int *logical, int *source, int *sink) __asm__("FUN_08380250");
};

int AudioManager::sourceSinkOf(const int *logical, int *source, int *sink)
{
    int haveSource = source != 0;
    int haveSink = sink != 0;
    if (haveSource & haveSink)
        return asMapSourceSink(*logical, *source, *sink);
    return 0;
}
