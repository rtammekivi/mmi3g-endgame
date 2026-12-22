/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

extern const unsigned versionInfoResponseId __asm__("d_09952604");

class CSGVersionInfoStub {
public:
    void sendVersionInfoError() __asm__("FUN_08fb99f4");

private:
    void sendError(unsigned id) __asm__("FUN_08fb9948");
};

void CSGVersionInfoStub::sendVersionInfoError()
{
    sendError(versionInfoResponseId);
}
