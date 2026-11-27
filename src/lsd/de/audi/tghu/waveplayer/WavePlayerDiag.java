/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.waveplayer;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.waveplayer.RingTonePlayer;
import de.audi.tghu.waveplayer.WavePlayerImpl;

public class WavePlayerDiag
implements SwDiagnosisGateway {
    private static final String CMD_PLAY_ONCE = "play.once";
    private static final String CMD_PLAY_REPEATEDLY = "play.repeatedly";
    private static final String CMD_PLAY_DEFAULT_ONCE = "play.default.once";
    private static final String CMD_PLAY_DEFAULT_REPEATEDLY = "play.default.repeatedly";
    private static final String CMD_ABORT = "abort";
    private final LogChannel lc = Framework.getLogChannel("Fw.Waveplayer.Ringtone");

    public String[] getCommands() {
        return new String[]{CMD_PLAY_ONCE, CMD_PLAY_REPEATEDLY, CMD_PLAY_DEFAULT_ONCE, CMD_PLAY_DEFAULT_REPEATEDLY, CMD_ABORT};
    }

    public int getId() {
        return 666;
    }

    public String[] getKeys() {
        return null;
    }

    public String getName() {
        return "Waveplayer";
    }

    public Object getValue(String string) {
        return null;
    }

    public int processCommand(String string, Object object) {
        RingTonePlayer ringTonePlayer;
        int n;
        try {
            n = Integer.parseInt(((String)object).trim());
            ringTonePlayer = WavePlayerImpl.getInstance().getRingTonePlayer(n);
        }
        catch (Exception exception) {
            this.lc.log(10000, 2033365, (Object)string, object);
            return -3;
        }
        this.lc.log(1000000, 2033366, (Object)string, (long)n);
        try {
            if (string.equals(CMD_PLAY_ONCE)) {
                return this.playOnce(ringTonePlayer);
            }
            if (string.equals(CMD_PLAY_REPEATEDLY)) {
                return this.playRepeatedly(ringTonePlayer);
            }
            if (string.equals(CMD_PLAY_DEFAULT_ONCE)) {
                return this.playDefaultOnce(ringTonePlayer);
            }
            if (string.equals(CMD_PLAY_DEFAULT_REPEATEDLY)) {
                return this.playDefaultRepeatedly(ringTonePlayer);
            }
            if (string.equals(CMD_ABORT)) {
                return this.abort(ringTonePlayer);
            }
            this.lc.log(10000, 2033367, (Object)string);
            return -10;
        }
        catch (Exception exception) {
            this.lc.log(10000, 2033368, (Object)string, (Throwable)exception);
            return -1;
        }
    }

    private int playOnce(RingTonePlayer ringTonePlayer) {
        ringTonePlayer.play(0);
        return 0;
    }

    private int playRepeatedly(RingTonePlayer ringTonePlayer) {
        ringTonePlayer.play(1);
        return 0;
    }

    private int playDefaultOnce(RingTonePlayer ringTonePlayer) {
        ringTonePlayer.playDefault(0);
        return 0;
    }

    private int playDefaultRepeatedly(RingTonePlayer ringTonePlayer) {
        ringTonePlayer.playDefault(1);
        return 0;
    }

    private int abort(RingTonePlayer ringTonePlayer) {
        ringTonePlayer.abort();
        return 0;
    }
}

