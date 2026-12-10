package de.audi.tghu.tone.app;

import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import java.io.FileInputStream;
import java.io.FileOutputStream;

class BtAbsoluteVolume
implements TimerListener {
    private static final String DEVICE = "/dev/a2dp_absvol";
    private final ToneAppFull tone;
    private final Timer timer;
    private int min;
    private int max = -1;
    private int level = -1;
    private int seq = -1;
    private int phoneLevel = -1;
    private int phoneVolume = -1;
    private boolean active;

    BtAbsoluteVolume(ToneAppFull toneAppFull) {
        this.tone = toneAppFull;
        this.timer = new Timer("BtAbsVolTimer", 200L, true, this);
        this.timer.start();
    }

    synchronized void updateRange(int n, int n2) {
        this.min = n;
        this.max = n2;
        this.tone.logger.app.log(1000000, "BtAbsoluteVolume range %1..%2", (long)n, (long)n2);
    }

    synchronized void updateVolume(int n, int n2) {
        if (n != this.tone.connStore.getActiveEntertainmentConnection()) {
            return;
        }
        this.level = n2;
        if (this.active) {
            this.write(n2 == this.phoneLevel ? this.phoneVolume : this.toAvrcp(n2));
        }
    }

    public void fireTimer(Timer timer) {
        try {
            this.poll();
        }
        catch (Throwable throwable) {
            this.tone.logger.app.log(10000, "BtAbsoluteVolume poll failed", (Object)throwable);
        }
        this.timer.restart();
    }

    public void cancelTimer(Timer timer) {
    }

    private synchronized void poll() {
        if (!"1".equals(System.getProperty("a2dp.bt"))) {
            this.active = false;
            return;
        }
        int n = this.tone.connStore.getActiveEntertainmentConnection();
        if (n == 0 || this.max <= this.min) {
            return;
        }
        String string = this.read();
        if (string == null) {
            return;
        }
        int n2 = string.indexOf(32);
        int n3 = string.indexOf(32, n2 + 1);
        if (n2 < 0 || n3 < 0) {
            return;
        }
        int n4 = Integer.parseInt(string.substring(0, n2));
        int n5 = Integer.parseInt(string.substring(n2 + 1, n3));
        if (!this.active) {
            this.active = true;
            this.seq = n4;
            this.phoneLevel = -1;
            if (this.level >= 0) {
                this.write(this.toAvrcp(this.level));
            } else {
                this.tone.dsi.getVolume(n);
            }
            return;
        }
        if (n4 == this.seq) {
            return;
        }
        this.seq = n4;
        this.phoneVolume = n5;
        this.phoneLevel = this.min + (n5 * (this.max - this.min) + 63) / 127;
        this.tone.logger.app.log(1000000, "BtAbsoluteVolume phone %1 -> level %2", (long)n5, (long)this.phoneLevel);
        if (this.phoneLevel != this.level) {
            this.tone.dsi.setVolume(n, (short)this.phoneLevel);
        }
    }

    private int toAvrcp(int n) {
        int n2 = ((n - this.min) * 127 + (this.max - this.min) / 2) / (this.max - this.min);
        return n2 < 0 ? 0 : (n2 > 127 ? 127 : n2);
    }

    private String read() {
        FileInputStream fileInputStream = null;
        try {
            fileInputStream = new FileInputStream(DEVICE);
            byte[] byArray = new byte[40];
            int n = fileInputStream.read(byArray);
            return n > 0 ? new String(byArray, 0, n).trim() : null;
        }
        catch (Exception exception) {
            return null;
        }
        finally {
            try {
                if (fileInputStream != null) {
                    fileInputStream.close();
                }
            }
            catch (Exception exception) {}
        }
    }

    private void write(int n) {
        if (n < 0 || this.max <= this.min) {
            return;
        }
        FileOutputStream fileOutputStream = null;
        try {
            fileOutputStream = new FileOutputStream(DEVICE);
            fileOutputStream.write((n + "\n").getBytes());
        }
        catch (Exception exception) {
            this.tone.logger.app.log(10000, "BtAbsoluteVolume write failed", (Object)exception);
        }
        finally {
            try {
                if (fileOutputStream != null) {
                    fileOutputStream.close();
                }
            }
            catch (Exception exception) {}
        }
    }
}
