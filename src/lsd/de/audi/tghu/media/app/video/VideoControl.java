/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video;

import de.audi.tghu.media.app.video.VideoContent;

public class VideoControl {
    private static final String LABEL = "[MC Video] VideoControl";
    private final VideoContent vc;
    private int playstate = 4;

    VideoControl(VideoContent videoContent) {
        this.vc = videoContent;
    }

    void updatePlayState(int n) {
        this.playstate = n;
        this.logPlaybackState();
    }

    public int getPlayState() {
        return this.playstate;
    }

    boolean isPlayingMenu() {
        return this.playstate == 10;
    }

    boolean isPaused() {
        return this.playstate == 5;
    }

    boolean isReadyToPlay() {
        return this.playstate == 1;
    }

    boolean isFastSeeking() {
        return this.playstate == 8 || this.playstate == 9;
    }

    boolean isSlowSeeking() {
        return this.playstate == 6 || this.playstate == 7;
    }

    void togglePlayPause() {
        switch (this.playstate) {
            case 3: 
            case 6: 
            case 7: 
            case 10: {
                this.vc.logger.main.log(10000000, 132251, (Object)LABEL, (long)this.playstate);
                this.vc.getAudioManager().mute();
                break;
            }
            default: {
                this.vc.logger.main.log(10000000, 132252, (Object)LABEL, (long)this.playstate);
                this.vc.getAudioManager().demute();
            }
        }
    }

    void next() {
        this.vc.logger.main.log(10000000, 132253, (Object)LABEL);
        if (this.vc.skipFwd()) {
            this.vc.getAudioManager().demute();
        }
    }

    void previous() {
        this.vc.logger.main.log(10000000, 132254, (Object)LABEL);
        if (this.vc.skipBwd()) {
            this.vc.getAudioManager().demute();
        }
    }

    private void logPlaybackState() {
        String string;
        if (this.vc.logger.dsi.getCurrentLogThreshold() < 100000000) {
            return;
        }
        switch (this.playstate) {
            case 0: {
                string = "INVALID";
                break;
            }
            case 2: {
                string = "NOT_READY_TO_PLAY";
                break;
            }
            case 5: {
                string = "PAUSED";
                break;
            }
            case 3: {
                string = "PLAYING";
                break;
            }
            case 10: {
                string = "PLAYING_MENU";
                break;
            }
            case 1: {
                string = "READY_TO_PLAY";
                break;
            }
            case 9: {
                string = "SEEK_FASTBW";
                break;
            }
            case 8: {
                string = "SEEK_FASTFW";
                break;
            }
            case 7: {
                string = "SEEK_SLOWBW";
                break;
            }
            case 6: {
                string = "SEEK_SLOWFW ";
                break;
            }
            case 4: {
                string = "STOPPED";
                break;
            }
            case 11: {
                string = "STOPPED_WITH_ERROR";
                break;
            }
            default: {
                string = Integer.toString(this.playstate);
            }
        }
        this.vc.logger.dsi.log(100000000, 132257, (Object)LABEL, (Object)string);
    }
}

