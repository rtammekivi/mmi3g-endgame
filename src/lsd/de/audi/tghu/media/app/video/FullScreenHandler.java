/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video;

import de.audi.atip.hmi.model.JoystickListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.video.VideoContent;

public class FullScreenHandler
implements TimerListener,
JoystickListener,
RangeListener {
    private static final String LABEL = "[MC Video] FullScreenHandler";
    private final Timer timer = new Timer(10000L, true, this);
    private final VideoContent vc;
    private final MediaModelBank mmb;

    FullScreenHandler(VideoContent videoContent) {
        this.vc = videoContent;
        this.mmb = videoContent.getModelBank();
        this.mmb.videoJoystickRange.setPressed(true);
        this.mmb.videoJoystickRange.setLimits(-10, 10, 1);
        this.mmb.videoJoystickSpeedDisclaimerRange.setLimits(-10, 10, 1);
        this.mmb.videoJoystickSpeedDisclaimerRange.setRangeListener(this);
        this.mmb.videoJoystickRange.setRangeListener(this);
        this.mmb.videoJoystickChoice.setChoiceListener(this);
    }

    void jumpToFullscreen() {
        if (this.isSpeedOK()) {
            this.mmb.videoChapterlistChoice.setValue(0);
            this.mmb.videoChaptersList.fireEvent(0);
        }
    }

    void setFullScreenMode(boolean bl) {
        int n = bl ? 1 : 0;
        this.mmb.fullscreenEnabledChoice.setValue(n);
    }

    void restartTimer() {
        this.timer.restart();
    }

    void stopTimer() {
        this.timer.cancel();
    }

    public void cancelTimer(Timer timer) {
    }

    public void fireTimer(Timer timer) {
        this.vc.logger.main.log(10000000, 132258, (Object)LABEL, timer.getDelay());
        this.jumpToFullscreen();
    }

    public void stickE(int n) {
        this.vc.logger.hmi.log(10000000, 132259, (Object)LABEL);
        this.vc.dsi.setMenuCmd(5);
    }

    public void stickN(int n) {
        this.vc.logger.hmi.log(10000000, 132260, (Object)LABEL);
        this.vc.dsi.setMenuCmd(3);
    }

    public void stickS(int n) {
        this.vc.logger.hmi.log(10000000, 132261, (Object)LABEL);
        this.vc.dsi.setMenuCmd(4);
    }

    public void stickW(int n) {
        this.vc.logger.hmi.log(10000000, 132262, (Object)LABEL);
        this.vc.dsi.setMenuCmd(6);
    }

    public void stickIdle(int n) {
    }

    public void stickSE(int n) {
    }

    public void stickSW(int n) {
    }

    public void stickNE(int n) {
    }

    public void stickNW(int n) {
    }

    public void itemSelected(int n, int n2, int n3) {
    }

    public void decrement(int n, int n2) {
        this.vc.logger.hmi.log(10000000, 132263, (Object)LABEL, (long)n, (long)n2);
        if (n == 20236) {
            this.vc.dsi.setMenuCmd(4);
        }
    }

    public void increment(int n, int n2) {
        this.vc.logger.hmi.log(10000000, 132264, (Object)LABEL, (long)n, (long)n2);
        if (n == 20236) {
            this.vc.dsi.setMenuCmd(3);
        }
    }

    public void keyTyped(int n) {
        this.vc.logger.hmi.log(10000000, 132265, (Object)LABEL, (long)n);
        if (n == 20235 || n == 20236) {
            this.vc.dsi.setMenuCmd(2);
        }
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    private boolean isSpeedOK() {
        if (this.vc.getModelBank().videoDisabledChoice.getValue() == 1) {
            this.vc.logger.main.log(10000000, 132266, (Object)LABEL);
            return false;
        }
        return true;
    }
}

