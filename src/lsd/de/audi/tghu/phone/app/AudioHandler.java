// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.phone.app;

import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import de.audi.atip.log.LogChannel;
import de.audi.atip.interapp.HMIAudioManagementListener;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.RingtoneHandler;
import de.audi.tghu.phone.app.TelephoneListener;

public class AudioHandler implements DSIAudioManagementListener, HMIAudioManagementListener
{
    private static AudioHandler instance;
    private LogChannel audio;
    private DSIAudioManagement audioManagement;
    private static final int[] audioConnections;
    private static final int PHONE_BT_DOWNLINK_MUTE = 1;
    private static final int PHONE_BT_DOWNLINK = 2;
    private static final int PHONE_BT_UPLINK = 4;
    private static final int PHONE_GSM_DOWNLINK = 8;
    private static final int PHONE_GSM_UPLINK = 16;
    private static final int PHONE_GSM_DOWNLINK_MUTE = 32;
    private static final int PHONE_HANDSET_1 = 64;
    private static final int PHONE_HANDSET_2 = 128;
    private static final int PHONE_HEADSET_1 = 256;
    private static final int PHONE_HEADSET_2 = 512;
    private static final int PHONE_BT_UPLINK_MUTE = 1024;
    private static final int PHONE_GSM_UPLINK_MUTE = 2048;
    private static final int PHONE_RINGTONE_PLAYER = 4096;
    private static final int[] audioConnectionMatrix;
    static final int IDLE = 0;
    static final int OUTBAND_RINGING = 1;
    static final int INBAND_RINGING = 2;
    static final int SIMAP_HANDSFREE = 3;
    static final int SIMAP_HANDSFREE_MUTE = 4;
    static final int SIMAP_BTHS1 = 5;
    static final int SIMAP_BTHS1_MUTE = 6;
    static final int SIMAP_BTHS2 = 7;
    static final int SIMAP_BTHS2_MUTE = 8;
    static final int SIMAP_HS1 = 9;
    static final int SIMAP_HS1_MUTE = 10;
    static final int SIMAP_HS2 = 11;
    static final int SIMAP_HS2_MUTE = 12;
    static final int HFP_HANDSFREE = 13;
    static final int HFP_HANDSFREE_MUTE = 14;
    static final int HFP_PRIVATE = 15;
    static final int HFP_PRIVATE_MUTE = 16;
    private int currentAudioConnections;
    private int ringingMode;
    
    static AudioHandler getInstance(final LogChannel logChannel) {
        if (AudioHandler.instance == null) {
            AudioHandler.instance = new AudioHandler(logChannel);
        }
        return AudioHandler.instance;
    }
    
    static AudioHandler getInstance() {
        return AudioHandler.instance;
    }
    
    private AudioHandler(final LogChannel audio) {
        this.currentAudioConnections = 0;
        this.ringingMode = 1;
        this.audio = audio;
        this.audio.log(10000000, 197456);
    }
    
    void stop() {
        this.unsetAudioManagement();
        AudioHandler.instance = null;
    }
    
    void updateAudioScenario(int n, int n2, boolean bl, int n3, int n4, int n5) {
        this.audio.log(10000000, 197457, (Object)new Integer(n), (Object)new Integer(n2), (Object)new Boolean(bl));
        this.ringingMode = n5;
        this.audio.log(10000000, 197458, (long)n3, (long)n4, (long)n5);
        int n6 = this.retrieveAudioScenario(n, n2, bl, n3, n4);
        this.setupAudioScenario(n6);
    }
    
    private int retrieveAudioScenario(int n, int n2, boolean bl, int n3, int n4) {
        if (n4 == 0 || n4 == 3) {
            this.audio.log(10000000, 197459);
            return 0;
        }
        if (n4 == 15) {
            if (n != 3 || !bl) {
                this.audio.log(10000000, 197460);
                return 1;
            }
            this.audio.log(10000000, 197461);
            return 2;
        }
        int n5 = this.handleModes(n, n2);
        if (n3 == 1) {
            this.audio.log(10000000, 197462);
            ++n5;
        }
        return n5;
    }
    
    private int handleModes(final int n, final int n2) {
        switch (n) {
            case 0:
            case 1:
            case 2:
            case 4: {
                return this.handleSIMMode(n2);
            }
            case 3: {
                return this.handleHFPMode(n2);
            }
            default: {
                this.audio.log(10000, 197463, n);
                return this.currentAudioConnections;
            }
        }
    }
    
    private int handleSIMMode(final int n) {
        switch (n) {
            case 0: {
                this.audio.log(10000000, 197464);
                return 3;
            }
            case 1: {
                this.audio.log(10000000, 197465);
                return 5;
            }
            case 2: {
                this.audio.log(10000000, 197466);
                return 7;
            }
            case 3: {
                this.audio.log(100000, 197467);
                return 9;
            }
            default: {
                this.audio.log(10000, 197468, n);
                return this.currentAudioConnections;
            }
        }
    }
    
    private int handleHFPMode(final int n) {
        switch (n) {
            case 0: {
                this.audio.log(10000000, 197469);
                return 13;
            }
            case 4: {
                this.audio.log(10000000, 197470);
                return 15;
            }
            default: {
                this.audio.log(10000, 197471, n);
                return this.currentAudioConnections;
            }
        }
    }
    
    private void setupAudioScenario(final int n) {
        this.audio.log(10000000, 197472, n);
        this.handleRingingTone(n);
        final int n2 = AudioHandler.audioConnectionMatrix[n];
        for (int i = 0; i < AudioHandler.audioConnections.length; ++i) {
            final int n3 = 1 << i;
            if (!isActive(this.currentAudioConnections, n3) && isActive(n2, n3)) {
                this.requestAudioConnection(AudioHandler.audioConnections[i]);
            }
        }
        for (int j = 0; j < AudioHandler.audioConnections.length; ++j) {
            final int n4 = 1 << j;
            if (!isActive(n2, n4)) {
                if (!isActive(this.currentAudioConnections, n4)) {
                    this.audio.log(10000000, "setupAudioScenario: Connection %1 (already or still) inactive, releasing it anyway!", AudioHandler.audioConnections[j]);
                }
                this.releaseAudioConnection(AudioHandler.audioConnections[j]);
            }
        }
    }
    
    private void handleRingingTone(final int n) {
        this.audio.log(10000000, "handleRingingTone: newScenario=%1, ringingMode=%2", n, this.ringingMode);
        if (!isActive(this.currentAudioConnections, 4096)) {
            this.audio.log(10000000, 197473);
            return;
        }
        final RingtoneHandler instance = RingtoneHandler.getInstance();
        if (n == 1) {
            if (!instance.isRingtonePlaying()) {
                this.audio.log(10000000, "handleRingingTone: Ringing audio connection is active and phone is NOT ringing, triggering ringtone!");
                instance.play(this.ringingMode);
            }
            else {
                this.audio.log(10000000, "handleRingingTone: Ringing audio connection is active, but phone is already ringing, NOT triggering ringtone!");
            }
            return;
        }
        this.audio.log(10000000, 197475);
        RingtoneHandler.getInstance().abortRingtone();
    }
    
    private static boolean isActive(final int n, final int n2) {
        return (n & n2) > 0;
    }
    
    private void updateAudioConnections(final int n, final boolean b) {
        this.audio.log(10000000, 197477, new Integer(n), new Boolean(b));
        for (int i = 0; i < AudioHandler.audioConnections.length; ++i) {
            if (AudioHandler.audioConnections[i] == n) {
                final int n2 = 1 << i;
                synchronized (this) {
                    if (b) {
                        this.currentAudioConnections |= n2;
                    }
                    else {
                        this.currentAudioConnections &= ~n2;
                    }
                    break;
                }
            }
        }
        if (!b) {
            this.audio.log(10000000, 197478, n);
            this.stopAudioDone(n);
        }
    }
    
    public void stopConnection(final int n) {
        if (!isPhoneAudioConnection(n)) {
            return;
        }
        this.audio.log(10000000, 197479, n);
        this.updateAudioConnections(n, false);
    }
    
    public void pauseConnection(final int n) {
        if (!isPhoneAudioConnection(n)) {
            return;
        }
        this.audio.log(10000000, 197482, n);
    }
    
    static boolean isPhoneAudioConnection(final int n) {
        for (int length = AudioHandler.audioConnections.length, i = 0; i < length; ++i) {
            if (n == AudioHandler.audioConnections[i]) {
                return true;
            }
        }
        return false;
    }
    
    public void startConnection(final int n) {
        if (!isPhoneAudioConnection(n)) {
            return;
        }
        this.audio.log(10000000, 197483, n);
        this.updateAudioConnections(n, true);
        if (TelephoneListener.getInstance().getCSHandler().getMPCallState() == 0) {
            this.startConnectionIdle(n);
            return;
        }
        switch (n) {
            case 104: {
                ModelAccess.setPhoneMuteModel(1);
                this.audio.log(10000000, 197484);
                this.fadeToAudioConnection(n);
                break;
            }
            case 106: {
                this.audio.log(10000000, 197485);
                break;
            }
            case 105: {
                this.audio.log(10000000, 197486);
                break;
            }
            case 107: {
                this.audio.log(10000000, 197487);
                break;
            }
            case 99: {
                ModelAccess.setPhoneMuteModel(1);
                this.audio.log(10000000, 197488);
                this.fadeToAudioConnection(n);
                break;
            }
            case 101: {
                this.audio.log(10000000, 197489);
                break;
            }
            case 100: {
                this.audio.log(10000000, 197490);
                break;
            }
            case 102: {
                this.audio.log(10000000, 197491);
                break;
            }
            case 110: {
                this.audio.log(10000000, 197492);
                break;
            }
            case 111: {
                this.audio.log(10000000, 197493);
                break;
            }
            case 98: {
                ModelAccess.setPhoneMuteModel(1);
                this.audio.log(10000000, 197494);
                this.fadeToAudioConnection(n);
                break;
            }
            case 103: {
                ModelAccess.setPhoneMuteModel(1);
                this.audio.log(10000000, 197495);
                this.fadeToAudioConnection(n);
                break;
            }
            default: {
                this.audio.log(100000, 197496, n);
                break;
            }
        }
    }
    
    private void startConnectionIdle(final int n) {
        if (n == 98 || n == 103) {
            this.audio.log(10000000, 197497, n);
            this.fadeToAudioConnection(n);
            return;
        }
        this.audio.log(10000000, 197498, n);
        this.releaseAudioConnection(n);
    }
    
    public void fadedIn(final int n) {
        if (!isPhoneAudioConnection(n)) {
            return;
        }
        this.audio.log(10000000, 197499, n);
        switch (n) {
            case 104: {
                this.audio.log(10000000, 197500);
                break;
            }
            case 106: {
                this.audio.log(10000000, 197501);
                break;
            }
            case 105: {
                this.audio.log(10000000, 197502);
                break;
            }
            case 107: {
                this.audio.log(10000000, 197503);
                break;
            }
            case 99: {
                this.audio.log(10000000, 197504);
                break;
            }
            case 101: {
                this.audio.log(10000000, 197505);
                break;
            }
            case 100: {
                this.audio.log(10000000, 197506);
                break;
            }
            case 102: {
                this.audio.log(10000000, 197507);
                break;
            }
            case 110: {
                this.audio.log(10000000, 197508);
                break;
            }
            case 111: {
                this.audio.log(10000000, 197509);
                break;
            }
            case 98: {
                this.audio.log(10000000, 197510, this.ringingMode);
                RingtoneHandler.getInstance().play(this.ringingMode);
                break;
            }
            case 103: {
                this.audio.log(10000000, 197511);
                break;
            }
            default: {
                this.audio.log(100000, 197512, n);
                break;
            }
        }
    }
    
    public void errorConnection(final int n, final int n2) {
        if (!isPhoneAudioConnection(n)) {
            return;
        }
        this.audio.log(10000, 197513, n, n2);
        this.updateAudioConnections(n, false);
    }
    
    public void responseActiveEntertainmentConnection(final int n, final int n2) {
    }
    
    public void responseActiveConnection(final int n, final int n2) {
        if (!isPhoneAudioConnection(n)) {
            return;
        }
        this.audio.log(10000000, 197514, n, n2);
    }
    
    public void asyncException(final int n, final String s, final int n2) {
        this.audio.log(10000, 197515, s, n, n2);
    }
    
    void requestAudioConnection(final int n) {
        this.audio.log(10000000, 197517, n);
        try {
            this.audioManagement.requestConnection(n);
        }
        catch (final DSIFatalException ex) {
            this.audio.log(10000, 197518, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.audio.log(10000, 197519, ex2);
        }
        catch (final NullPointerException ex3) {
            this.audio.log(10000, 197520);
        }
    }
    
    private void fadeToAudioConnection(final int n) {
        this.audio.log(10000000, 197521, n);
        try {
            this.audioManagement.fadeToConnection(n);
        }
        catch (final DSIFatalException ex) {
            this.audio.log(10000, 197522, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.audio.log(10000, 197523, ex2);
        }
        catch (final NullPointerException ex3) {
            this.audio.log(10000, 197524);
        }
    }
    
    private void releaseAudioConnection(final int n) {
        this.audio.log(10000000, 197525, n);
        try {
            this.audioManagement.releaseConnection(n);
        }
        catch (final DSIFatalException ex) {
            this.audio.log(10000, 197526, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.audio.log(10000, 197527, ex2);
        }
        catch (final NullPointerException ex3) {
            this.audio.log(10000, 197528);
        }
    }
    
    public void updateAMAvailable(final boolean b, final int n) {
    }
    
    public void updateAMAvailable(final boolean b) {
        this.audio.log(10000000, 197529, b ? " available!" : "unavailable!");
        RingtoneHandler.getInstance().updateAMAvailable(b);
        if (!b) {
            this.audio.log(10000000, 197530);
            return;
        }
        this.audio.log(10000000, 197531);
        final TelephoneListener instance = TelephoneListener.getInstance();
        this.updateAudioScenario(instance.getTelMode(), instance.getHandsFreeMode(), instance.getFeatureHandler().supportsInbandRinging(), ModelAccess.getModels().muteMicrophoneChoice.getValue(), instance.getCSHandler().getMPCallState(), this.ringingMode);
    }
    
    private void stopAudioDone(final int n) {
        this.audio.log(10000000, 197532, n);
        try {
            this.audioManagement.stopAudioDone(n);
        }
        catch (final DSIFatalException ex) {
            this.audio.log(10000, 197533, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.audio.log(10000, 197534, ex2);
        }
        catch (final NullPointerException ex3) {
            this.audio.log(10000, 197535);
        }
    }
    
    void setAudioManagement(final DSIAudioManagement audioManagement) {
        if (audioManagement != null) {
            this.audioManagement = audioManagement;
        }
    }
    
    void unsetAudioManagement() {
        this.audioManagement = null;
    }
    
    int getCurrentAudioConnections() {
        return this.currentAudioConnections;
    }
    
    static {
        AudioHandler.instance = null;
        audioConnections = new int[] { 106, 104, 105, 99, 100, 101, 110, 111, 0, 0, 107, 102, 98, 103 };
        audioConnectionMatrix = new int[] { 0, 4096, 2, 24, 2072, 120, 2168, 184, 2232, 312, 2360, 568, 2616, 6, 1030, 7, 1031 };
    }
}
