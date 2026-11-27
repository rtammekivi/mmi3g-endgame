/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.MediaSource;
import de.audi.tghu.media.app.video.VideoContent;

public class PMBlockingHandler
implements ButtonListener {
    private static final String LABEL = "[MC Video] PMBlockingHandler";
    public static final int BLOCKED_BY_TMP_PM_REQUEST = 0;
    public static final int BLOCKED_BY_MEDIUM_PM_REQUEST = 1;
    public static final int BLOCKED_NOT_BLOCKED = 2;
    private static final int PM_LEVEL_UNKNOWN = 0;
    private static final int PM_LEVEL_KNOWN = 1;
    private static final int PM_ABORT_ENABLED = 1;
    private int currentlyBlockedBy = 2;
    private final VideoContent vc;
    private final MediaModelBank mmb;

    PMBlockingHandler(VideoContent videoContent) {
        this.vc = videoContent;
        this.mmb = this.vc.getModelBank();
        this.mmb.dvdChildLockDisplayBackChoice.setValue(1);
        this.mmb.dvdChildLockAbortButton.setButtonListener(this);
    }

    public int getBlockedBy() {
        return this.currentlyBlockedBy;
    }

    public void setBlockedByPM(int n, long l) {
        this.vc.logger.main.log(10000000, "%1.setBlockedByPM(%2, %3)", (Object)LABEL, (long)n, l);
        this.mmb.dvdChildLockLevelLabel.setText(Long.toString(l));
        this.setBlockedByPM(n);
    }

    public void setBlockedByPM(int n) {
        this.vc.logger.main.log(10000000, "%1.setBlockedByPM(%2)", (Object)LABEL, (long)n);
        this.currentlyBlockedBy = n;
        switch (n) {
            case 1: {
                this.mmb.dvdChildLockLevelKnownChoice.setValue(0);
                this.showErrorScreen(true);
                break;
            }
            case 0: {
                this.mmb.dvdChildLockLevelKnownChoice.setValue(1);
                this.showErrorScreen(true);
                break;
            }
            default: {
                this.showErrorScreen(false);
            }
        }
    }

    public void keyTyped(int n) {
        this.vc.logger.hmi.log(10000000, "%1.keyTyped(%2)", (Object)LABEL, (long)n);
        this.showErrorScreen(false);
        this.vc.dsi.denyTempPMLRequest();
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    private void showErrorScreen(boolean bl) {
        MediaSource mediaSource = this.vc.getMediaSource();
        if (mediaSource == null) {
            this.vc.logger.main.log(100000, "%2.showErrorScreen(%1) MediaSource is null!", bl, (Object)LABEL);
            return;
        }
        this.vc.logger.main.log(10000000, "%2.showErrorScreen(%1)", bl, (Object)LABEL);
        if (bl) {
            if (this.vc.getMediaSource().getError() == 0) {
                this.vc.getMediaSource().setError(2);
                this.vc.mediaPlayer.sourceCtrl.flushActiveMediaGroup();
            }
        } else if (this.vc.getMediaSource().getError() == 2) {
            this.vc.getMediaSource().setError(0);
            this.vc.mediaPlayer.sourceCtrl.flushActiveMediaGroup();
        }
    }
}

