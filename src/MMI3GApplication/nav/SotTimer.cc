/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
int tickCount() __asm__("FUN_08e882c4");

class SotTimer {
public:
    int isElapsed(int milliseconds) const __asm__("FUN_08f3c9f8");

private:
    int m_start;
};

int SotTimer::isElapsed(int milliseconds) const
{
    if (milliseconds <= 10)
        return tickCount() > m_start;
    return tickCount() > m_start + milliseconds / 10;
}
