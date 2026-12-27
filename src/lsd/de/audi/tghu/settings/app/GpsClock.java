package de.audi.tghu.settings.app;

import de.audi.atip.base.Framework;
import de.audi.atip.sysapp.SysApp;
import de.audi.tghu.fwhmi.AndroidAutoLink;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.util.Date;
import java.util.StringTokenizer;
import org.dsi.ifc.carkombi.SClockTime;

public class GpsClock
implements Runnable {
    private static final String FILE = "/HBpersistence/gpstime";
    private static final String GPS = "/dev/ndr/name/sensor/GPS/AllGps";
    private static final String LOG = "/tmp/gpstime.log";
    private static final int ZONE_UNKNOWN = 999;
    private static final long POLL_MS = 60000L;
    private static final long CONFIRM_MS = 10000L;
    private static final long STEADY_MS = 2000L;
    private static final int STEADY = 3;
    private static final long TOLERANCE_MS = 30000L;
    private static final long CLUSTER_WAIT_MS = 60000L;
    private static final long RETRY_MS = 60000L;
    private static final long RETRY_MAX_MS = 3600000L;
    private final AppSettings appSettings;
    private boolean enabled;
    private int zone = ZONE_UNKNOWN;
    private boolean summer = true;
    private boolean valid;
    private boolean settled;
    private long steadySince;
    private long nextSet;
    private long retry = RETRY_MS;
    private int reports;
    private long gpsOffset;

    GpsClock(AppSettings appSettings) {
        this.appSettings = appSettings;
        this.load();
        Thread thread = new Thread((Runnable)this, "GpsClock");
        thread.setDaemon(true);
        thread.start();
    }

    synchronized boolean isSelectable() {
        return this.valid || this.enabled;
    }

    synchronized boolean isEnabled() {
        return this.enabled;
    }

    synchronized void setEnabled(boolean bl) {
        this.enabled = bl;
        this.changed();
    }

    int getZoneIndex() {
        return GpsTime.zoneIndex(this.zone == ZONE_UNKNOWN ? GpsTime.DEFAULT_ZONE : this.zone);
    }

    synchronized void setZoneIndex(int n) {
        this.zone = GpsTime.zone(n);
        this.changed();
    }

    boolean hasSummer() {
        return GpsTime.hasSummer(GpsTime.zone(this.getZoneIndex()));
    }

    boolean getSummer() {
        return this.summer;
    }

    synchronized void setSummer(boolean bl) {
        this.summer = bl;
        this.changed();
    }

    private void changed() {
        this.settled = false;
        this.nextSet = 0L;
        this.retry = RETRY_MS;
        this.save();
        GpsClock.log((this.enabled ? "on" : "off") + ", zone " + (this.zone == ZONE_UNKNOWN ? "from the clock" : GpsTime.zoneName(GpsTime.zoneIndex(this.zone))) + ", automatic summer time " + (this.summer ? "on" : "off"));
        this.notifyAll();
    }

    public void run() {
        byte[] byArray = new byte[GpsTime.RECORD];
        boolean bl = false;
        long l = 0L;
        int n = 0;
        while (true) {
            try {
                synchronized (this) {
                    while (bl && !this.enabled) {
                        n = 0;
                        this.wait();
                    }
                }
                long l2 = GpsTime.received(byArray, GpsClock.read(byArray));
                long l3 = GpsTime.correct(l2);
                long l4 = System.currentTimeMillis();
                if (l3 == GpsTime.INVALID) {
                    n = 0;
                } else {
                    long l5 = l3 - l4;
                    n = n > 0 && Math.abs(l5 - l) <= STEADY_MS ? n + 1 : 1;
                    l = l5;
                    if (n == STEADY) {
                        this.steadySince = l4;
                        if (!bl) {
                            bl = true;
                            GpsClock.log("receiver date " + GpsClock.utc(l2) + (l2 == l3 ? "" : ", 1024 weeks back, taken as " + GpsClock.utc(l3)));
                        }
                    }
                    if (n >= STEADY) {
                        this.post(l5);
                    }
                }
                synchronized (this) {
                    this.wait(this.settled ? 0L : n > 0 && n < STEADY ? CONFIRM_MS : POLL_MS);
                }
            }
            catch (InterruptedException interruptedException) {
                return;
            }
            catch (Throwable throwable) {
                GpsClock.log("" + throwable);
                try {
                    Thread.sleep(POLL_MS);
                }
                catch (InterruptedException interruptedException) {
                    return;
                }
            }
        }
    }

    private void post(final long l) {
        AndroidAutoLink.later(new Runnable(){

            public void run() {
                GpsClock.this.check(l);
            }
        });
    }

    private synchronized void check(long l) {
        this.gpsOffset = l;
        if (!this.valid) {
            this.valid = true;
            this.appSettings.combiProcessor.updateTimeSourceAvailability();
        }
        this.settled = this.enabled && this.appSettings.combiProcessor.clockSourceIndex == 0;
        if (!this.enabled || this.appSettings.dsiCarKombi == null || this.settled) {
            return;
        }
        SysApp sysApp = Framework.getSysApp();
        long l2 = System.currentTimeMillis();
        if (!sysApp.isClockAdjusted() && l2 - this.steadySince < CLUSTER_WAIT_MS) {
            return;
        }
        long l3 = l2 + l;
        long l4 = sysApp.getCurrentTime();
        if (this.zone == ZONE_UNKNOWN) {
            this.zone = sysApp.isClockAdjusted() ? GpsTime.guessZone(l3, l4, this.summer) : GpsTime.DEFAULT_ZONE;
            this.appSettings.showTimeZone();
            this.changed();
        }
        long l5 = GpsTime.local(l3, this.zone, this.summer);
        this.settled = Math.abs(l5 - l4) <= TOLERANCE_MS;
        if (this.settled || l2 < this.nextSet) {
            return;
        }
        this.nextSet = l2 + this.retry;
        this.retry = Math.min(this.retry * 2L, RETRY_MAX_MS);
        this.reports = 3;
        GpsClock.log("clock " + GpsClock.utc(l4) + " set to " + GpsClock.utc(l5) + (CombiProcessor.isSpeedBelowThreshold() ? ", standing" : ", moving"));
        this.appSettings.applyClock(new Date(l5), l5 / GpsTime.DAY != l4 / GpsTime.DAY);
    }

    synchronized void reported(SClockTime sClockTime) {
        if (this.reports == 0) {
            return;
        }
        --this.reports;
        long l = GpsTime.local(System.currentTimeMillis() + this.gpsOffset, this.zone, this.summer) % GpsTime.DAY;
        long l2 = (long)(sClockTime.getHours() * 3600 + sClockTime.getMinutes() * 60 + sClockTime.getSecunds()) * 1000L;
        long l3 = Math.abs(l2 - l);
        l3 = Math.min(l3, GpsTime.DAY - l3);
        if (l3 <= TOLERANCE_MS) {
            this.retry = RETRY_MS;
        }
        GpsClock.log("cluster reports " + sClockTime.getHours() + ":" + sClockTime.getMinutes() + ":" + sClockTime.getSecunds() + ", " + l3 / 1000L + " s off");
    }

    private static int read(byte[] byArray) {
        FileInputStream fileInputStream = null;
        int n = 0;
        try {
            int n2;
            fileInputStream = new FileInputStream(GPS);
            while (n < byArray.length && (n2 = fileInputStream.read(byArray, n, byArray.length - n)) > 0) {
                n += n2;
            }
        }
        catch (Exception exception) {
            n = 0;
        }
        finally {
            GpsClock.close(fileInputStream);
        }
        return n;
    }

    private static void close(FileInputStream fileInputStream) {
        try {
            if (fileInputStream != null) {
                fileInputStream.close();
            }
        }
        catch (Exception exception) {
        }
    }

    private void load() {
        FileInputStream fileInputStream = null;
        try {
            if (!new File(FILE).exists()) {
                return;
            }
            byte[] byArray = new byte[32];
            fileInputStream = new FileInputStream(FILE);
            int n = fileInputStream.read(byArray);
            StringTokenizer stringTokenizer = new StringTokenizer(new String(byArray, 0, Math.max(n, 0)));
            boolean bl = Integer.parseInt(stringTokenizer.nextToken()) == 1;
            int n2 = Integer.parseInt(stringTokenizer.nextToken());
            int n3 = Integer.parseInt(stringTokenizer.nextToken());
            if (GpsTime.zoneIndex(n2) >= 0 || n2 == ZONE_UNKNOWN) {
                this.zone = n2;
            }
            this.summer = n3 == 1;
            this.enabled = bl;
        }
        catch (Exception exception) {
            GpsClock.log(FILE + ": " + exception);
        }
        finally {
            GpsClock.close(fileInputStream);
        }
    }

    private void save() {
        GpsClock.write(FILE, (this.enabled ? "1 " : "0 ") + this.zone + (this.summer ? " 1\n" : " 0\n"), false);
    }

    private static void log(String string) {
        GpsClock.write(LOG, System.currentTimeMillis() + " " + string + "\n", true);
    }

    private static synchronized void write(String string, String string2, boolean bl) {
        FileOutputStream fileOutputStream = null;
        try {
            fileOutputStream = new FileOutputStream(string, bl);
            fileOutputStream.write(string2.getBytes());
        }
        catch (Exception exception) {
        }
        finally {
            try {
                if (fileOutputStream != null) {
                    fileOutputStream.close();
                }
            }
            catch (Exception exception) {
            }
        }
    }

    private static String utc(long l) {
        long l2 = l / 1000L % 86400L;
        long l3 = l / GpsTime.DAY;
        int n = 1970;
        while (GpsTime.days(n + 1, 1, 1) <= l3) {
            ++n;
        }
        int n2 = 1;
        while (n2 < 12 && GpsTime.days(n, n2 + 1, 1) <= l3) {
            ++n2;
        }
        return n + "-" + n2 + "-" + (l3 - GpsTime.days(n, n2, 1) + 1L) + " " + l2 / 3600L + ":" + l2 / 60L % 60L + ":" + l2 % 60L;
    }
}
