package de.audi.tghu.tone.app.volume.popup;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.HMIServicePopin;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.RangeModelApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.sysapp.SystemModelBank;
import de.audi.tghu.tone.app.conn.ConnectionStore;
import java.io.File;
import java.util.Arrays;

public class VolumePopup {
    public static final int EVOLUTION_SCREEN_ID = 51;
    public static final int BASIC_SCREEN_ID = 110109;
    static final boolean BASIC = SysConst.getSysConst(28) == 2;
    static final int SCREEN_ID = BASIC ? BASIC_SCREEN_ID : EVOLUTION_SCREEN_ID;
    private static final String OFF_FILE = "/HBpersistence/volume_popup_off";
    private static final int CONN_ON_OFF_MUTE = 3;
    private static final int CONN_PHONE_DUMMY = 100;
    private static volatile boolean enabled = !new File(OFF_FILE).exists();

    private final HMIService hmiService;
    private final ConnectionStore connStore;
    private final VolumeMap volumeMap = new VolumeMap();
    private final ChoiceModelApp title;
    private final ChoiceModelApp disabled;
    private final RangeModelApp range;
    private AudioSource foreground = new AudioSource(AudioSource.ENT_VOL_LOCK);
    private boolean contentEnabled = true;
    private boolean startupFinished;

    public VolumePopup(HMIService hmiService, ConnectionStore connStore, SystemModelBank models) {
        this.hmiService = hmiService;
        this.connStore = connStore;
        this.title = models.volumePopupTitleChoice;
        this.disabled = models.volumePopupDisabledChoice;
        this.range = models.volumePopupRange;
        this.range.setLimits(-100, 100, 1);
        int[] started = connStore.getStartedConnections();
        for (int i = 0; i < started.length; ++i) {
            this.startupFinished |= started[i] != CONN_ON_OFF_MUTE;
        }
        this.disableContent();
        this.connStateChanged();
    }

    public static boolean isEnabled() {
        return enabled;
    }

    public static void setEnabled(boolean on) {
        enabled = on;
        try {
            if (on) {
                new File(OFF_FILE).delete();
            } else {
                new File(OFF_FILE).createNewFile();
            }
        }
        catch (Throwable throwable) {
        }
    }

    public void connectionStarted(int connection) {
        if (connection != CONN_ON_OFF_MUTE) {
            this.startupFinished = true;
        }
        if (connection == CONN_PHONE_DUMMY) {
            this.foreground = this.getForegroundSource();
            return;
        }
        this.connStateChanged();
    }

    public void connStateChanged() {
        this.foreground = this.getForegroundSource();
        switch (this.foreground.type) {
            case AudioSource.ENT_VOL_LOCK: {
                this.disableContent();
                break;
            }
            case AudioSource.ENT_MUTE: {
                break;
            }
            default: {
                this.enableContent();
            }
        }
        if (this.title.getValue() != this.foreground.titleText) {
            this.title.setValue(this.foreground.titleText);
        }
        this.setVolume();
    }

    public void volumeChanged(int connection, int volume) {
        this.volumeMap.update(connection, volume);
        if (AudioSource.typeOf(connection) == this.foreground.type) {
            this.setVolume();
        }
    }

    public void updateLimits(int min, int max) {
        if (min != this.range.getMinimum() || max != this.range.getMaximum()) {
            this.range.setLimits(min, max, 1);
        }
    }

    public void show() {
        if (enabled) {
            ((HMIServicePopin)((Object)this.hmiService)).showPopin(0, SCREEN_ID);
        }
    }

    public void hide() {
        ((HMIServicePopin)((Object)this.hmiService)).removePopin(0, SCREEN_ID);
    }

    private void setVolume() {
        int volume = this.volumeMap.getVolume(this.foreground, this.connStore.getActiveEntertainmentConnection());
        if (volume != -1 && volume != this.range.getValue() && volume >= this.range.getMinimum() && volume <= this.range.getMaximum()) {
            this.range.setValue(volume);
        }
    }

    private void enableContent() {
        if (this.startupFinished && !this.contentEnabled) {
            this.contentEnabled = true;
            this.disabled.setValue(0);
        }
    }

    private void disableContent() {
        if (this.contentEnabled) {
            this.contentEnabled = false;
            this.disabled.setValue(1);
        }
    }

    private AudioSource getForegroundSource() {
        int[] started = this.connStore.getStartedConnections();
        if (started.length == 0) {
            return new AudioSource(this.connStore.hasPausedConnections() ? AudioSource.ENT_MUTE : AudioSource.ENT_VOL_LOCK);
        }
        Object[] sources = new Object[started.length];
        for (int i = 0; i < started.length; ++i) {
            sources[i] = new AudioSource(AudioSource.typeOf(started[i]));
        }
        Arrays.sort(sources);
        return (AudioSource)sources[0];
    }
}
