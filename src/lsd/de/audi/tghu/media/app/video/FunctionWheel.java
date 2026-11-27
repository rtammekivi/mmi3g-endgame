/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.video.VideoContent;
import org.dsi.ifc.media.EntryInfo;

public class FunctionWheel
implements ButtonListener,
ChoiceListener {
    private static final String LABEL = "[MC Video] FunctionWheel";
    private static final byte UNDEF = -1;
    private static final byte MODEL_DISABLED = 0;
    private static final byte MODEL_ENABLED = 1;
    private final VideoContent vc;
    private final MediaModelBank mmb;
    private long numVideoAngles = -1L;
    private long activeVideoAngle = -1L;

    FunctionWheel(VideoContent videoContent) {
        this.vc = videoContent;
        this.mmb = this.vc.getModelBank();
        this.mmb.videoFwPlayPauseButton.setButtonListener(this);
        this.mmb.videoFwForwardButton.setButtonListener(this);
        this.mmb.videoFwBackwardButton.setButtonListener(this);
        this.mmb.videoFwNextButton.setButtonListener(this);
        this.mmb.videoFwPrevButton.setButtonListener(this);
        this.mmb.videoFwMenuButton.setButtonListener(this);
        this.mmb.videoFwCameraButton.setButtonListener(this);
        this.mmb.videofwFullscreenButton.setButtonListener(this);
        this.mmb.videoChapterNumberLabel.setText("");
    }

    void setPlayPosition(String string) {
        if (!this.vc.videoControl.isPaused() && !string.equals(this.mmb.videoPlayPositionLabel.getText())) {
            this.mmb.videoPlayPositionLabel.setText(string);
        }
    }

    void setTitleAndChapter(EntryInfo entryInfo) {
        this.mmb.videoChapterNumberLabel.setText(Long.toString(entryInfo.trackNo));
    }

    void togglePauseButton(int n) {
        this.mmb.videoFwPlayPauseButton.setPressed(n == 5);
    }

    void setForwardButtonPressed(boolean bl) {
        this.mmb.videoFwForwardButton.setPressed(bl);
    }

    void setBackwardButtonPressed(boolean bl) {
        this.mmb.videoFwBackwardButton.setPressed(bl);
    }

    void updateNumVideoAngles(long l) {
        this.numVideoAngles = l;
        int n = l > 1L ? 1 : 0;
        this.mmb.videoFwCameraButtonAvailableChoice.setValue(n);
    }

    void updateActiveVideoAngle(long l) {
        this.activeVideoAngle = l;
    }

    void reset() {
        this.mmb.videoChapterNumberLabel.setText("--");
        this.mmb.videoPlayPositionLabel.setText("--:--");
        this.mmb.discNameLabel.setText("");
        this.mmb.videoFwPlayPauseButton.setPressed(false);
    }

    public void keyTyped(int n) {
        this.vc.logger.hmi.log(10000000, 132265, (Object)LABEL, (long)n);
        switch (n) {
            case 20230: {
                this.vc.videoControl.togglePlayPause();
                break;
            }
            case 20229: {
                this.vc.videoControl.next();
                break;
            }
            case 20231: {
                this.vc.videoControl.previous();
                break;
            }
            case 20228: {
                this.vc.dsi.setMenuCmd(1);
                this.vc.logger.sm.log(1000000, 132309, (Object)this.vc.getContentName());
                this.mmb.videoFwMenuButton.fireEvent(0);
                break;
            }
            case 20348: {
                this.mmb.videofwFullscreenButton.fireEvent(0);
                break;
            }
            case 20225: {
                this.vc.logger.main.log(10000000, 132310);
                long l = this.getNextVideoAngle();
                if (!(l == -1L)) {
                    this.vc.dsi.setVideoAngle(l);
                }
                break;
            }
            case 20224: 
            case 20227: {
                break;
            }
            default: {
                this.vc.logger.hmi.log(10000, 132311, (long)n);
            }
        }
    }

    public void keyPressed(int n) {
        this.vc.logger.hmi.log(10000000, 132312, (Object)LABEL, (long)n);
        switch (n) {
            case 20227: {
                if (!this.vc.seeking()) {
                    this.vc.getAudioManager().demute();
                    this.vc.fastFwd();
                }
                break;
            }
            case 20224: {
                if (!this.vc.seeking()) {
                    this.vc.getAudioManager().demute();
                    this.vc.fastBwd();
                }
                break;
            }
            default:
        }
    }

    public void keyReleased(int n) {
        this.vc.logger.hmi.log(10000000, 132313, (Object)LABEL, (long)n);
        switch (n) {
            case 20227: {
                if (this.vc.seekingFwd()) {
                    this.vc.play();
                }
                break;
            }
            case 20224: {
                if (this.vc.seekingBwd()) {
                    this.vc.play();
                }
                break;
            }
            default:
        }
    }

    public void itemSelected(int n, int n2, int n3) {
    }

    private long getNextVideoAngle() {
        if (this.numVideoAngles == -1L) {
            this.vc.logger.main.log(10000, 132314, (Object)LABEL);
            return -1L;
        }
        if (this.activeVideoAngle == -1L) {
            this.vc.logger.main.log(10000, 132315, (Object)LABEL);
            return -1L;
        }
        long l = this.activeVideoAngle + 1L;
        if (l > this.numVideoAngles) {
            l = 1L;
        }
        return l;
    }
}

