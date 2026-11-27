/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.waveplayer;

import de.audi.tghu.waveplayer.ATIPServices;
import de.audi.tghu.waveplayer.RingTonePlayer;
import de.audi.tghu.waveplayer.SystemTonePlayer;
import de.audi.tghu.waveplayer.WavePlayer;
import de.audi.tghu.waveplayer.WavePlayerClient;
import de.audi.tghu.waveplayer.WavePlayerMaster;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.waveplayer.DSIWavePlayer;
import org.dsi.ifc.waveplayer.DSIWavePlayerListener;

public class WavePlayerImpl
implements WavePlayer {
    private WavePlayerMaster ringToneMaster;
    private WavePlayerMaster systemToneMaster;
    private int lastSessionID;
    private boolean dsiRingToneRegistered;
    private boolean dsiSystemToneRegistered;

    private WavePlayerImpl() {
        this.init();
    }

    public void init() {
        this.lastSessionID = -1;
        this.dsiRingToneRegistered = false;
        this.dsiSystemToneRegistered = false;
        this.ringToneMaster = new WavePlayerMaster(ATIPServices.getLogChannel("Fw.Waveplayer.Ringtone"));
        this.systemToneMaster = new WavePlayerMaster(ATIPServices.getLogChannel("Fw.Waveplayer.Systemtone"));
    }

    public DSIWavePlayerListener getRingToneListener() {
        return this.ringToneMaster.getDSIListener();
    }

    public DSIWavePlayerListener getSystemToneListener() {
        return this.systemToneMaster.getDSIListener();
    }

    public void registerRingTonePlayer(DSIWavePlayer dSIWavePlayer) {
        this.ringToneMaster.lc.log(10000000, 2033361, (Object)dSIWavePlayer);
        this.ringToneMaster.registerDSI(dSIWavePlayer);
        this.dsiRingToneRegistered = true;
        try {
            dSIWavePlayer.setNotification(new short[]{2, 1}, (DSIListener)this.ringToneMaster.getDSIListener());
        }
        catch (Exception exception) {
            this.ringToneMaster.lc.log(10000, 2033362, (Object)dSIWavePlayer, (Throwable)exception);
        }
    }

    public void registerSystemTonePlayer(DSIWavePlayer dSIWavePlayer) {
        this.systemToneMaster.lc.log(10000000, 2033363, (Object)dSIWavePlayer);
        this.systemToneMaster.registerDSI(dSIWavePlayer);
        this.dsiSystemToneRegistered = true;
        try {
            dSIWavePlayer.setNotification(new short[]{2}, (DSIListener)this.systemToneMaster.getDSIListener());
        }
        catch (Exception exception) {
            this.ringToneMaster.lc.log(10000, 2033364, (Object)dSIWavePlayer, (Throwable)exception);
        }
    }

    public boolean areDSIsRegistered() {
        return this.dsiRingToneRegistered && this.dsiSystemToneRegistered;
    }

    public RingTonePlayer getRingTonePlayer() {
        return new WavePlayerClient(this.ringToneMaster, this.nextSessionID());
    }

    public SystemTonePlayer getSystemTonePlayer() {
        return new WavePlayerClient(this.systemToneMaster, this.nextSessionID());
    }

    RingTonePlayer getRingTonePlayer(int n) throws IllegalArgumentException {
        if (n <= this.lastSessionID) {
            throw new IllegalArgumentException("SessionID " + n + " already in use!");
        }
        return new WavePlayerClient(this.ringToneMaster, n);
    }

    private synchronized int nextSessionID() {
        ++this.lastSessionID;
        return this.lastSessionID;
    }

    public static WavePlayerImpl getInstance() {
        return SingletonHolder.instance;
    }

    private static class SingletonHolder {
        static final WavePlayerImpl instance = new WavePlayerImpl();

        private SingletonHolder() {
        }
    }
}

