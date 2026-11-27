/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video;

import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.video.VideoContent;
import org.dsi.ifc.media.ListEntry;

public class PlayingFolderHandler
implements TimerListener {
    private static final String LABEL = "[MC Video] PlayingFolderHandler";
    private final Timer timer = new Timer(5000L, true, this);
    private final VideoContent vc;

    PlayingFolderHandler(VideoContent videoContent) {
        this.vc = videoContent;
    }

    void restartTimer() {
        this.timer.restart();
    }

    void stopTimer() {
        this.timer.cancel();
    }

    void showPlayingFolder() {
        ListEntry[] listEntryArray = this.vc.folderPath.getPlayingPath();
        if (listEntryArray == null) {
            this.vc.logger.main.log(100000, 132382, (Object)LABEL);
        } else if (this.vc.folderPath.isBrowsingFolderEqualsPlayingFolder()) {
            this.vc.logger.main.log(10000000, 132383, (Object)LABEL);
        } else {
            this.vc.logger.main.log(10000000, 132384, (Object)LABEL);
            this.vc.dsi.changeBrowsingFolder(listEntryArray);
        }
    }

    public void fireTimer(Timer timer) {
        this.vc.logger.main.log(10000000, 132258, (Object)LABEL, timer.getDelay());
        ListEntry[] listEntryArray = this.vc.folderPath.getPlayingPath();
        if (listEntryArray != null) {
            this.showPlayingFolder();
            this.vc.titleList.jumpToChapterList();
            this.vc.getModelBank().mediaMvVideoSyncChoice.setStatus(1);
        } else {
            this.vc.logger.main.log(100000, 132385, (Object)LABEL);
        }
    }

    public void cancelTimer(Timer timer) {
    }
}

