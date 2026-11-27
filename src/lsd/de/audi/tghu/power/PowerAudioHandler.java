/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.power;

import de.audi.atip.base.Framework;
import de.audi.atip.interapp.HMIAudioManagementListener;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.power.PowerManagerImpl;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;

public class PowerAudioHandler
implements DSIAudioManagementListener,
HMIAudioManagementListener {
    boolean found;
    boolean initialized;
    boolean standbyMuteActive = false;
    boolean standbyMutePaused = false;
    boolean audioManagementAvailable = false;
    private boolean muteTillFirstScreen = true;
    private DSIAudioManagement dsiAudio;
    public int activeEntCon = -1;
    int connectionToRequest = -1;
    int announcementToRequest = -1;
    boolean muteRequested = false;
    private LogChannel logAudio = Framework.getLogChannel("Fw.Power.Audio");

    public void enableAudioHandling() {
        this.muteTillFirstScreen = false;
    }

    public void setDeviceService(DSIBase dSIBase) {
        this.logAudio.log(10000000, 2032688, (Object)dSIBase);
        this.dsiAudio = (DSIAudioManagement)dSIBase;
        this.found = true;
        int n = PowerManagerImpl.getCurrentPowerState();
        if (n == 3 || n == 5 || n == 0 || n == -1) {
            this.mute();
        } else {
            this.demute();
        }
    }

    public void asyncException(int n, String string, int n2) {
        this.logAudio.log(10000000, 2032689, (Object)string, (long)n2, (long)n);
    }

    public void errorConnection(int n, int n2) {
        if (n == 3) {
            this.logAudio.log(10000, 2032690, (long)n, (long)n2);
        }
    }

    public void fadedIn(int n) {
        if (n == 3) {
            System.out.println("AS: 5");
        }
    }

    public void pauseConnection(int n) {
        if (n == 3) {
            this.logAudio.log(1000000, 2032691);
            this.standbyMutePaused = true;
            this.callStopAudioDone(n);
            System.out.println("AS: 6");
        }
    }

    public void responseActiveConnection(int n, int n2) {
    }

    public void responseActiveEntertainmentConnection(int n, int n2) {
    }

    public void startConnection(int n) {
        if (n == 3) {
            if (!this.muteRequested) {
                this.logAudio.log(1000000, 2032692);
                this.demute();
                return;
            }
            this.logAudio.log(1000000, 2032693);
            this.standbyMuteActive = true;
            this.standbyMutePaused = false;
            System.out.println("AS: 3");
        }
    }

    public void stopConnection(int n) {
        if (n == 3) {
            this.logAudio.log(1000000, 2032694, (long)n);
            this.standbyMutePaused = false;
            this.standbyMuteActive = false;
            this.callStopAudioDone(n);
            System.out.println("AS: 4");
        }
    }

    public void mute() {
        this.muteRequested = true;
        this.logAudio.log(1000000, 2032695);
        if (this.dsiAudio != null) {
            try {
                System.out.println("AS: 2");
                this.dsiAudio.requestConnection(3);
            }
            catch (DSIFatalException dSIFatalException) {
                this.logAudio.log(10000, 2032696, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logAudio.log(10000, 2032696, (Throwable)dSINonFatalException);
            }
        }
    }

    public void muteAfterAMAvailable() {
        this.logAudio.log(1000000, "Going to mute Standby after amAvailable");
        if (this.dsiAudio != null) {
            try {
                System.out.println("AS: 2");
                this.dsiAudio.requestConnection(3);
            }
            catch (DSIFatalException dSIFatalException) {
                this.logAudio.log(10000, 2032696, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logAudio.log(10000, 2032696, (Throwable)dSINonFatalException);
            }
        }
    }

    public void demute() {
        if (this.muteTillFirstScreen) {
            this.logAudio.log(1000000, 2032697);
            this.mute();
            return;
        }
        this.muteRequested = false;
        this.logAudio.log(1000000, 2032698);
        if (this.dsiAudio != null) {
            try {
                System.out.println("AS: 7");
                this.dsiAudio.releaseConnection(3);
            }
            catch (DSIFatalException dSIFatalException) {
                this.logAudio.log(10000, 2032699, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logAudio.log(10000, 2032699, (Throwable)dSINonFatalException);
            }
        }
    }

    public void updateAMAvailable(boolean bl) {
        this.audioManagementAvailable = bl;
        if (this.audioManagementAvailable) {
            this.logAudio.log(10000000, 2032700);
            System.out.println("AS: 1");
            this.muteAfterAMAvailable();
        }
    }

    public void updateAMAvailable(boolean bl, int n) {
    }

    private void callStopAudioDone(int n) {
        try {
            this.logAudio.log(1000000, 2032701, (long)n);
            this.dsiAudio.stopAudioDone(n);
        }
        catch (Exception exception) {
            this.logAudio.log(10000, 2032702, (long)n, (Throwable)exception);
        }
    }

    private void setNotification(short[] sArray) {
        if (this.dsiAudio != null) {
            try {
                this.logAudio.log(10000000, 2032703);
                this.dsiAudio.setNotification(sArray, (DSIListener)this);
            }
            catch (DSIFatalException dSIFatalException) {
                this.logAudio.log(10000, 2032704, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logAudio.log(100000, 2032704, (Throwable)dSINonFatalException);
            }
        }
    }
}

