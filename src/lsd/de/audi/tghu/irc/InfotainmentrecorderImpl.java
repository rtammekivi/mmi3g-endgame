/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.irc;

import de.audi.atip.base.Framework;
import de.audi.atip.irc.InfotainmentRecorder;
import de.audi.atip.log.LogChannel;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorder;

public class InfotainmentrecorderImpl
implements InfotainmentRecorder {
    private static InfotainmentrecorderImpl instance;
    private static final LogChannel log;
    private DSIInfotainmentRecorder dsi = null;

    private InfotainmentrecorderImpl() {
    }

    public static InfotainmentrecorderImpl getInstance() {
        if (instance == null) {
            instance = new InfotainmentrecorderImpl();
        }
        return instance;
    }

    public void logScreenChange(int n) {
        log.log(10000000, 2032581, (long)n);
        if (this.dsi != null) {
            try {
                this.dsi.mMIPanel_LogEntry("" + n);
            }
            catch (DSINonFatalException dSINonFatalException) {
                log.log(10000, 2032582, (long)n);
            }
            catch (DSIFatalException dSIFatalException) {
                log.log(1000, 2032582, (long)n);
            }
        }
    }

    public void logSystemState(int n) {
        log.log(10000000, 2032583, (long)n);
        if (this.dsi != null) {
            try {
                this.dsi.backupTrigger(n);
            }
            catch (DSINonFatalException dSINonFatalException) {
                log.log(10000, 2032584, (long)n);
            }
            catch (DSIFatalException dSIFatalException) {
                log.log(1000, 2032584, (long)n);
            }
        }
    }

    public void setDsi(DSIInfotainmentRecorder dSIInfotainmentRecorder) {
        this.dsi = dSIInfotainmentRecorder;
    }

    static {
        log = Framework.getLogChannel("Fw.IRC");
    }
}

