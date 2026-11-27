/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.phone.app.AudioHandler;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.waveplayer.RingTonePlayer;
import de.audi.tghu.waveplayer.WavePlayerListener;

public class RingtoneHandler
implements WavePlayerListener {
    private static RingtoneHandler instance = null;
    private LogChannel audio;
    private HMIService hmi;
    private RingTonePlayer ringtonePlayer;
    private short activeRingtone = 0;
    private int ringtonePlaying = -1;
    private boolean defaultRingtone = false;
    private boolean amAvalaible = false;
    private boolean ringtoneSelectMenuActive = false;

    static RingtoneHandler getInstance(LogChannel logChannel, HMIService hMIService) {
        if (instance == null) {
            instance = new RingtoneHandler(logChannel, hMIService);
        }
        return instance;
    }

    public static RingtoneHandler getInstance() {
        return instance;
    }

    private RingtoneHandler(LogChannel logChannel, HMIService hMIService) {
        this.audio = logChannel;
        this.hmi = hMIService;
        this.initRingtonesList();
        this.audio.log(10000000, 197737);
    }

    void setRingtoneSelectMenuActive(boolean bl) {
        this.audio.log(10000000, "RingtoneHandler.setRingtoneSelectMenuActive( %1 )", bl);
        this.ringtoneSelectMenuActive = bl;
    }

    void updateAMAvailable(boolean bl) {
        this.amAvalaible = bl;
        if (bl && this.ringtoneSelectMenuActive) {
            this.audio.log(1000000, "RingtoneHandler.updateAMAvailable( %1 ) Ringtone menu active => restore audio", bl);
            AudioHandler.getInstance().requestAudioConnection(98);
        }
    }

    void stop() {
        this.unsetRingtonePlayer();
    }

    void initRingtonesList() {
        ListModelApp listModelApp = ModelAccess.getModels().ringTonesList;
        listModelApp.clear();
        listModelApp.setMaxColumns(1);
        listModelApp.addRow(new TextListCell(this.hmi.getText(37000)));
        listModelApp.addRow(new TextListCell(this.hmi.getText(37002)));
        listModelApp.addRow(new TextListCell(this.hmi.getText(37003)));
        listModelApp.addRow(new TextListCell(this.hmi.getText(37004)));
        listModelApp.addRow(new TextListCell(this.hmi.getText(37005)));
        listModelApp.addRow(new TextListCell(this.hmi.getText(37006)));
        listModelApp.addRow(new TextListCell(this.hmi.getText(37007)));
        listModelApp.addRow(new TextListCell(this.hmi.getText(37008)));
        listModelApp.addRow(new TextListCell(this.hmi.getText(37009)));
        listModelApp.addRow(new TextListCell(this.hmi.getText(37001)));
    }

    void setSelectedRingTone() {
        ModelAccess.getModels().ringTonesList.setSelected(this.activeRingtone);
    }

    void setRingTone(short s) {
        if (!this.amAvalaible) {
            this.audio.log(100000, "setRingTone: id=%1 (ignored, AM not available)", (long)s);
            return;
        }
        this.audio.log(10000000, 197738, (long)s);
        try {
            this.ringtonePlayer.setPlayTone(s);
        }
        catch (NullPointerException nullPointerException) {
            this.audio.log(10000, 197739);
        }
    }

    void play(int n) {
        if (!this.amAvalaible) {
            this.audio.log(100000, "play: mode=%2, defaultRingtone=%1 (ignored, AM not available)", this.defaultRingtone, (long)n);
            return;
        }
        this.audio.log(10000000, 197740, this.defaultRingtone, (long)n);
        if (this.defaultRingtone) {
            this.playDefaultRingtone(n);
        } else {
            this.playRingtone(n);
        }
    }

    private void playRingtone(int n) {
        this.audio.log(10000000, 197741, (long)n);
        try {
            this.ringtonePlayer.play(n);
        }
        catch (NullPointerException nullPointerException) {
            this.audio.log(10000, 197742);
        }
    }

    private void playDefaultRingtone(int n) {
        this.audio.log(10000000, 197743, (long)n);
        try {
            this.ringtonePlayer.playDefault(n);
        }
        catch (NullPointerException nullPointerException) {
            this.audio.log(10000, 197744);
        }
    }

    void abortRingtone() {
        if (!this.amAvalaible) {
            this.audio.log(100000, "abortRingtone: ringtonePlaying=%1 (ignored, AM not available)", (long)this.ringtonePlaying);
            return;
        }
        this.audio.log(10000000, 197745, (long)this.ringtonePlaying);
        if (!this.isRingtonePlaying()) {
            this.audio.log(10000000, 197746);
            return;
        }
        try {
            this.ringtonePlayer.abort();
        }
        catch (NullPointerException nullPointerException) {
            this.audio.log(10000, 197747);
        }
    }

    public void state(int n) {
        this.audio.log(10000000, 197748, (long)n);
        this.ringtonePlaying = n;
        switch (n) {
            case 0: {
                this.audio.log(10000000, 197749);
                break;
            }
            case 1: 
            case 3: {
                this.audio.log(10000000, 197750);
                break;
            }
            case 2: {
                this.audio.log(10000000, 197751);
                break;
            }
            case -1:
            default: {
                this.audio.log(100000, 197752, (long)n);
            }
        }
    }

    public void playToneInfo(short s) {
        this.audio.log(10000000, 197753, (long)s);
        this.activeRingtone = s;
        this.setSelectedRingTone();
    }

    void setRingtonePlayer(RingTonePlayer ringTonePlayer) {
        if (ringTonePlayer != null) {
            this.ringtonePlayer = ringTonePlayer;
        }
    }

    void unsetRingtonePlayer() {
        this.ringtonePlayer = null;
    }

    boolean isRingtonePlaying() {
        return this.ringtonePlaying == 0;
    }

    void setRingtonePlaying(int n) {
        this.ringtonePlaying = n;
    }

    public boolean getDefaultRingtone() {
        return this.defaultRingtone;
    }

    void setDefaultRingtone(boolean bl) {
        this.audio.log(10000000, 197754, bl);
        this.defaultRingtone = bl;
    }
}

