// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.tone.app;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.sound.DSISound;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;

public class DSIHandlerBase
{
    private final Logger logger;
    DSIAudioManagement dsiAudio;
    DSISound dsiSound;
    private boolean dsiSoundAttrsRegistered;
    private final Object mutex;
    
    DSIHandlerBase(final Logger logger) {
        this.dsiSoundAttrsRegistered = false;
        this.mutex = new Object();
        this.logger = logger;
    }
    
    void registerDSI(final DSISound dsiSound) {
        this.logger.app.log(1000000, "%1.registerDSI( %2 )", this, dsiSound);
        this.dsiSound = dsiSound;
    }
    
    void setDSISoundNotifications(final SoundListener soundListener, final short[] array) {
        try {
            synchronized (this.mutex) {
                if (!this.dsiSoundAttrsRegistered) {
                    this.logger.dsisound.log(1000000, "%1.setDSISoundNotifications(%2, %3)", this, soundListener, array);
                    this.dsiSound.setNotification(array, soundListener);
                    this.dsiSoundAttrsRegistered = true;
                }
                else {
                    this.logger.dsisound.log(1000000, "%1.setDSISoundNotifications() Already registered!", this);
                }
            }
        }
        catch (final Exception ex) {
            this.logger.dsisound.log(1000, "DSIHandlerBase.setDSISoundNotifications() failed!", ex);
        }
    }
    
    void deregisterDSISound() {
        this.logger.dsisound.log(1000000, 655387);
        this.dsiSound = null;
    }
    
    void registerDSI(final DSIAudioManagement dsiAudio) {
        this.logger.app.log(10000000, 655388, this, dsiAudio);
        this.dsiAudio = dsiAudio;
    }
    
    void deregisterDSIAudioManagement() {
        this.logger.dsiaudio.log(1000000, 655389);
        this.dsiAudio = null;
    }
    
    void fadeToConnection(final int n) {
        try {
            if (this.isDSIAudioManagementAvailable("fadeToConnection")) {
                this.logger.dsiaudio.log(10000000, 655390, n);
                this.dsiAudio.fadeToConnection(n);
            }
        }
        catch (final Exception ex) {
            this.logger.dsiaudio.log(10000, 655391, ex);
        }
    }
    
    void requestConnection(final int n) {
        try {
            if (this.isDSIAudioManagementAvailable("requestConnection")) {
                this.logger.dsiaudio.log(10000000, 655392, n);
                this.dsiAudio.requestConnection(n);
            }
        }
        catch (final Exception ex) {
            this.logger.dsiaudio.log(10000, 655393, ex);
        }
    }
    
    public void releaseConnection(final int n) {
        try {
            if (this.isDSIAudioManagementAvailable("releaseConnection")) {
                this.logger.dsiaudio.log(10000000, 655394, n);
                this.dsiAudio.releaseConnection(n);
            }
        }
        catch (final Exception ex) {
            this.logger.dsiaudio.log(10000, 655395, ex);
        }
    }
    
    void increaseVolume(final int n) {
        this.increaseVolume(2, n);
    }
    
    void increaseVolume(final int n, final int n2) {
        if (n2 < 0) {
            this.logger.app.log(1000, 655396);
            return;
        }
        try {
            if (this.isDSISoundAvailable("increaseVolume")) {
                this.logger.benchmark.log(1000000, 655397, n, n2);
                this.logger.dsisound.log(10000000, 655397, n, n2);
                this.dsiSound.increaseVolume(n, (short)n2);
            }
        }
        catch (final Exception ex) {
            this.logger.dsisound.log(10000, 655398, ex);
        }
    }
    
    void decreaseVolume(final int n) {
        this.decreaseVolume(2, n);
    }
    
    void decreaseVolume(final int n, final int n2) {
        if (n2 < 0) {
            this.logger.app.log(1000, 655396);
            return;
        }
        try {
            if (this.isDSISoundAvailable("decreaseVolume")) {
                this.logger.benchmark.log(1000000, 655399, n, n2);
                this.logger.dsisound.log(10000000, 655399, n, n2);
                this.dsiSound.decreaseVolume(n, (short)n2);
            }
        }
        catch (final Exception ex) {
            this.logger.dsisound.log(10000, 655400, ex);
        }
    }
    
    boolean isDSISoundAvailable() {
        return this.dsiSound != null;
    }
    
    boolean isDSISoundAvailable(final String s) {
        if (this.dsiSound != null) {
            return true;
        }
        this.logger.dsisound.log(10000, 655401, this, s);
        return false;
    }
    
    boolean isDSIAudioManagementAvailable(final String s) {
        if (this.dsiAudio != null) {
            return true;
        }
        this.logger.dsiaudio.log(10000, 655402, this, s);
        return false;
    }
    
    public void stopAudioDone(final int n) {
        try {
            if (this.isDSIAudioManagementAvailable("stopAudioDone")) {
                this.logger.dsiaudio.log(10000000, 655403, n);
                this.dsiAudio.stopAudioDone(n);
            }
        }
        catch (final Exception ex) {
            this.logger.dsiaudio.log(10000, 655404, n, ex);
        }
    }
}
