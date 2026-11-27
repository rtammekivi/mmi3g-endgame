/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video;

import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.video.VideoContent;

public class CmdBlockedHandler
implements TimerListener {
    private static final String LABEL = "[MC Video] CmdBlockedHandler";
    private static final int ICON_HIDDEN = 0;
    private static final int ICON_VISIBLE = 1;
    private static final int BUTTON_DISABLED = 0;
    private static final int BUTTON_ENABLED = 1;
    private final Timer blockedIconHideTimer = new Timer(2000L, true, this);
    private final VideoContent vc;
    private final MediaModelBank mb;

    CmdBlockedHandler(VideoContent videoContent) {
        this.vc = videoContent;
        this.mb = videoContent.getModelBank();
    }

    void updateCmdBlockingMask(int n) {
        if (this.vc.logger.main.getCurrentLogThreshold() != 100000000) {
            this.vc.logger.main.log(10000000, 132327, (Object)LABEL, (long)n);
        } else {
            this.vc.logger.main.log(100000000, 132328, (Object)LABEL, (Object)Integer.toBinaryString(n), (long)n);
        }
        this.updateStatus(2048, this.mb.videoFwMenuButton, n);
        this.updateStatus(128, this.mb.videoFwNextButton, n);
        this.updateStatus(64, this.mb.videoFwPrevButton, n);
        this.updateStatus(256, this.mb.videoFwForwardButton, n);
        this.updateStatus(512, this.mb.videoFwBackwardButton, n);
        this.updateStatus(524288, this.mb.videoFwPlayPauseButton, n);
    }

    void responseCmdBlocked(int n) {
        this.vc.logger.main.log(10000000, 132329, (Object)LABEL, (long)n);
        this.mb.dvdBlockedCommandChoice.setValue(1);
        this.blockedIconHideTimer.restart();
    }

    private void updateStatus(int i, ButtonModelApp buttonModelApp, int i2) {
        int i3 = i == (i2 & i) ? 0 : 1;
        if (i3 != buttonModelApp.getStatus()) {
            this.vc.logger.main.log(10000000, 132330, (Object) LABEL, (Object) buttonModelApp, i3);
            buttonModelApp.setStatus(i3);
        }
    }

    public void cancelTimer(Timer timer) {
    }

    public void fireTimer(Timer timer) {
        this.vc.logger.main.log(10000000, 132331, (Object)LABEL);
        this.mb.dvdBlockedCommandChoice.setValue(0);
    }
}

