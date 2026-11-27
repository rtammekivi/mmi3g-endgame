/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.sdsmanager.app;

import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.SDSService;
import java.lang.ref.WeakReference;
import java.util.ArrayList;
import java.util.List;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.sss.DSISSS;

abstract class SDSAdapter
implements SDSService,
DSIListener {
    protected static short[] attributes;
    private static WeakReference instanceRef;
    protected LogChannel lc;
    protected DSISSS dsiSSS;
    protected List devices = new ArrayList();

    SDSAdapter(LogChannel logChannel) {
        this.lc = logChannel;
        instanceRef = new WeakReference(this);
        this.devicesChanged();
    }

    void stop() {
        this.unsetDSI();
        this.lc = null;
        instanceRef = null;
    }

    static SDSAdapter getInstance() {
        return (SDSAdapter)instanceRef.get();
    }

    void setDSI(DSISSS dSISSS) {
        this.lc.log(10000000, 1310894, (Object)dSISSS);
        this.dsiSSS = dSISSS;
        try {
            this.dsiSSS.setNotification(attributes, (DSIListener)this);
        }
        catch (DSIFatalException dSIFatalException) {
            this.lc.log(10000, 1310895, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.lc.log(10000, 1310896, (Throwable)dSINonFatalException);
        }
    }

    void unsetDSI() {
        this.dsiSSS = null;
    }

    void addDevices(final int[] array) {
        if (array == null) {
            return;
        }
        Integer n;
        for (int length = array.length, i = 0; i < length; ++i) {
            n = new Integer(array[i]);
            if (this.devices.contains(n)) {
                this.lc.log(10000, 1310897, n);
            }
            else {
                this.devices.add(n);
            }
        }
        this.devicesChanged();
    }

    abstract void startSession();

    abstract void abortSession(boolean var1);

    abstract void sendPTTChoice();

    abstract void devicesChanged();

    abstract boolean isSDSPaused();

    abstract boolean isSDSReady();

    abstract boolean isSDSWaitingForLanguage();

    abstract void resetSDS();

    abstract boolean isSDSHelpActive();

    abstract void setLanguage(String var1);

    abstract boolean isSDSEnding();

    abstract boolean isSDSAborting();

    abstract boolean isSDSVolumeSettingActive();

    abstract void setSDSVolumeSettingActive(boolean var1);

    abstract boolean isRegisteringSDSCalls();

    public abstract boolean isSDSInactive();
    public abstract void removeVideoContext(int var1);
    public abstract void sendSDSEvent(int var1);
}
