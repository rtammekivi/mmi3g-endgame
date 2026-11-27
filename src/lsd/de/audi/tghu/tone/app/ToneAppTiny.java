/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.storage.StorageManager;
import de.audi.tghu.tone.app.DSIAudioListenerBase;
import de.audi.tghu.tone.app.DSIHandlerBase;
import de.audi.tghu.tone.app.Logger;
import de.audi.tghu.tone.app.ToneAppBase;
import de.audi.tghu.tone.app.ToneModelBank;
import de.audi.tghu.tone.app.conn.ConnectionStore;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.sound.DSISound;

public class ToneAppTiny
extends ToneAppBase
implements RangeListener {
    private final DSIAudioManagementListener dsiAudioListener;
    private final DSIHandlerBase dsi;

    ToneAppTiny(Logger logger, HMIService hMIService, StorageManager storageManager) {
        super(logger, hMIService, new ConnectionStore(), new ToneModelBank(), storageManager);
        this.dsi = new DSIHandlerBase(logger);
        this.dsiAudioListener = new DSIAudioListenerBase(this);
        this.modelBank.volumeRange.setRangeListener(this);
    }

    public DSIHandlerBase getDSIHandler() {
        return this.dsi;
    }

    DSIAudioManagementListener getDSIAudioManagementListener() {
        return this.dsiAudioListener;
    }

    short[] getSoundNotifications() {
        return new short[]{2};
    }

    DSIAudioManagement getDSIAudio() {
        return this.dsi.dsiAudio;
    }

    DSISound getDSISound() {
        return this.dsi.dsiSound;
    }

    public void decrement(int n, int n2) {
        this.dsi.decreaseVolume(n2);
    }

    public void increment(int n, int n2) {
        this.dsi.increaseVolume(n2);
    }

    public void keyTyped(int n) {
        this.toggleOnOffButton();
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }
}

