/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.base.Framework;
import de.audi.atip.interapp.HMIAudioManagementListener;
import de.audi.tghu.swdl.app.SwdlApp;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;

public class AudioMgmtDSIHandler
implements DSIAudioManagementListener,
HMIAudioManagementListener {
    DSIAudioManagement audioDSI;
    SwdlApp engApp;
    boolean hasAudioConnection;
    boolean isAudible;

    public AudioMgmtDSIHandler(SwdlApp swdlApp) {
        this.engApp = swdlApp;
    }

    public void responseActiveConnection(int n, int n2) {
    }

    public void pauseConnection(int n) {
    }

    public void fadedIn(int n) {
    }

    public void startConnection(int n) {
    }

    public void stopConnection(int n) {
    }

    void deinit() {
        this.audioDSI = null;
    }

    void init(DSIAudioManagement dSIAudioManagement) {
        this.audioDSI = dSIAudioManagement;
    }

    void requestAudio(int n) {
        try {
            SwdlApp.logDSI.log(10000000, 0x11011E, (long)n);
            if (this.audioDSI != null) {
                this.audioDSI.requestConnection(n);
            } else {
                SwdlApp.logDSI.log(100000, 0x11011F, (long)n);
            }
        }
        catch (DSINonFatalException dSINonFatalException) {
            SwdlApp.logDSI.log(10000, 0x110120, (long)n, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            SwdlApp.logDSI.log(1000, 0x110120, (long)n, (Throwable)dSIFatalException);
        }
    }

    void returnAudio(int n) {
        try {
            SwdlApp.logDSI.log(10000000, 0x110121, (long)n);
            if (this.audioDSI != null) {
                this.audioDSI.releaseConnection(n);
            } else {
                SwdlApp.logDSI.log(100000, 0x110122, (long)n);
            }
        }
        catch (DSINonFatalException dSINonFatalException) {
            SwdlApp.logDSI.log(10000, 1114403, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            SwdlApp.logDSI.log(1000, 1114404, (Throwable)dSIFatalException);
        }
    }

    public void asyncException(int n, String string, int n2) {
    }

    public void errorConnection(int n, int n2) {
    }

    public void responseActiveEntertainmentConnection(int n, int n2) {
    }

    public void updateAMAvailable(boolean bl, int n) {
    }

    public void updateAMAvailable(boolean bl) {
        if (this.engApp.isSWDLEntered() && bl && !Framework.getSysApp().isSwdlActive()) {
            this.engApp.muteAudio("AudioMgmtDSIHandler.updateAMAvailable", false);
        }
    }
}

