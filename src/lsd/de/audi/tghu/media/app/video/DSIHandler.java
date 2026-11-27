/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video;

import de.audi.tghu.media.app.video.FolderPath;
import de.audi.tghu.media.app.video.VideoContent;
import org.dsi.ifc.media.DSIMedia;
import org.dsi.ifc.media.ListEntry;

public class DSIHandler {
    private static final String LABEL = "[MC Video] DSIHandler";
    private final VideoContent vc;

    DSIHandler(VideoContent videoContent) {
        this.vc = videoContent;
    }

    public void requestList(long l) {
        DSIMedia dSIMedia = this.vc.getDSI();
        if (dSIMedia == null) {
            this.vc.logger.dsi.log(10000, 132340, (Object)"[MC Video]");
            return;
        }
        this.vc.logger.dsi.log(10000000, 132341, (Object)"[MC Video]", l);
        try {
            dSIMedia.requestList(0L, 0, 0, l);
        }
        catch (Exception exception) {
            this.vc.logger.dsi.log(10000, 132342, (Object)"[MC Video]", l, (Throwable)exception);
        }
    }

    public void changeBrowsingFolder(ListEntry[] listEntryArray) {
        DSIMedia dSIMedia = this.vc.getDSI();
        if (dSIMedia == null) {
            this.vc.logger.dsi.log(10000, 132343, (Object)"[MC Video]");
            return;
        }
        if (this.vc.logger.main.getCurrentLogThreshold() < 100000000) {
            this.vc.logger.dsi.log(10000000, 132344, (Object)"[MC Video]");
        } else {
            this.vc.logger.dsi.log(100000000, 132345, (Object)"[MC Video]", (Object)FolderPath.toString(listEntryArray));
        }
        try {
            dSIMedia.changeFolder(listEntryArray);
        }
        catch (Exception exception) {
            this.vc.logger.dsi.log(10000, 132346, (Object)"[MC Video]", (Object)FolderPath.toString(listEntryArray), (Throwable)exception);
        }
    }

    public void setChapter(long l) {
        DSIMedia dSIMedia = this.vc.getDSI();
        if (dSIMedia == null) {
            this.vc.logger.dsi.log(10000, 132347, (Object)"[MC Video]");
            return;
        }
        this.vc.logger.dsi.log(10000000, 132348, (Object)"[MC Video]", l);
        try {
            dSIMedia.setEntry(l, 0);
        }
        catch (Exception exception) {
            this.vc.logger.dsi.log(10000, 132349, (Object)"[MC Video]", l, (Throwable)exception);
        }
    }

    public void setMenuCmd(int n) {
        DSIMedia dSIMedia = this.vc.getDSI();
        if (dSIMedia == null) {
            this.vc.logger.dsi.log(10000, 132350, (Object)"[MC Video]");
            return;
        }
        this.vc.logger.dsi.log(10000000, 132351, (Object)"[MC Video]", (long)n);
        try {
            dSIMedia.executeMenuCmd(n);
        }
        catch (Exception exception) {
            this.vc.logger.dsi.log(10000, 132352, (Object)"[MC Video]", (long)n, (Throwable)exception);
        }
    }

    public void seek(int n, int n2) {
        DSIMedia dSIMedia = this.vc.getDSI();
        if (dSIMedia == null) {
            this.vc.logger.dsi.log(10000, 132353, (Object)"[MC Video]");
            return;
        }
        this.vc.logger.dsi.log(10000000, 132354, (Object)"[MC Video]", (long)n, (long)n2);
        try {
            dSIMedia.seek(n, n2);
        }
        catch (Exception exception) {
            this.vc.logger.dsi.log(10000, 132355, (Object)"[MC Video]", (long)n, (long)n2, (Throwable)exception);
        }
    }

    public void nextStillPicture(int n) {
        DSIMedia dSIMedia = this.vc.getDSI();
        if (dSIMedia == null) {
            this.vc.logger.dsi.log(10000, 132356, (Object)"[MC Video]");
            return;
        }
        this.vc.logger.dsi.log(10000000, 132357, (Object)"[MC Video]", (long)n);
        try {
            dSIMedia.requestStillSkip(n);
        }
        catch (Exception exception) {
            this.vc.logger.dsi.log(10000, 132358, (Object)"[MC Video]", (long)n, (Throwable)exception);
        }
    }

    public void setVideoAngle(long l) {
        DSIMedia dSIMedia = this.vc.getDSI();
        if (dSIMedia == null) {
            this.vc.logger.dsi.log(10000, 132359, (Object)"[MC Video]");
            return;
        }
        this.vc.logger.dsi.log(10000000, 132360, (Object)"[MC Video]", l);
        try {
            dSIMedia.setVideoAngle(l);
        }
        catch (Exception exception) {
            this.vc.logger.dsi.log(10000, 132361, (Object)"[MC Video]", l, (Throwable)exception);
        }
    }

    public void setVideoFormat(int n) {
        DSIMedia dSIMedia = this.vc.getDSI();
        if (dSIMedia == null) {
            this.vc.logger.dsi.log(10000, 132362, (Object)"[MC Video]");
            return;
        }
        this.vc.logger.dsi.log(10000000, 132363, (Object)"[MC Video]", (long)n);
        try {
            dSIMedia.setVideoFormat(n);
        }
        catch (Exception exception) {
            this.vc.logger.dsi.log(10000, 132364, (Object)"[MC Video]", (long)n, (Throwable)exception);
        }
    }

    public void setVideoNorm(int n) {
        DSIMedia dSIMedia = this.vc.getDSI();
        if (dSIMedia == null) {
            this.vc.logger.dsi.log(10000, 132365, (Object)"[MC Video]");
            return;
        }
        this.vc.logger.dsi.log(10000000, 132366, (Object)"[MC Video]", (long)n);
        try {
            dSIMedia.setVideoNorm(n);
        }
        catch (Exception exception) {
            this.vc.logger.dsi.log(10000, 132367, (Object)"[MC Video]", (long)n, (Throwable)exception);
        }
    }

    public void setAudioStream(int n) {
        DSIMedia dSIMedia = this.vc.getDSI();
        if (dSIMedia == null) {
            this.vc.logger.dsi.log(10000, 132368, (Object)"[MC Video]");
            return;
        }
        this.vc.logger.dsi.log(10000000, 132369, (Object)"[MC Video]", (long)n);
        try {
            dSIMedia.setAudioStream(n);
        }
        catch (Exception exception) {
            this.vc.logger.dsi.log(10000, 132370, (Object)"[MC Video]", (long)n, (Throwable)exception);
        }
    }

    public void setSubtitle(int n) {
        DSIMedia dSIMedia = this.vc.getDSI();
        if (dSIMedia == null) {
            this.vc.logger.dsi.log(10000, 132371, (Object)"[MC Video]");
            return;
        }
        this.vc.logger.dsi.log(10000000, 132372, (Object)"[MC Video]", (long)n);
        try {
            dSIMedia.setSubtitleLanguage(n);
        }
        catch (Exception exception) {
            this.vc.logger.dsi.log(10000, 132373, (Object)"[MC Video]", (long)n, (Throwable)exception);
        }
    }

    public void setChildlockLevel(int n) {
        DSIMedia dSIMedia = this.vc.getDSI();
        if (dSIMedia == null) {
            this.vc.logger.dsi.log(100000, 132374, (Object)"[MC Video]");
            return;
        }
        this.vc.logger.dsi.log(10000000, 132375, (Object)"[MC Video]", (long)n);
        try {
            dSIMedia.setParentalML(n);
        }
        catch (Exception exception) {
            this.vc.logger.dsi.log(10000, 132376, (Object)"[MC Video]", (long)n, (Throwable)exception);
        }
    }

    public void requestDetailInfo(long l) {
        DSIMedia dSIMedia = this.vc.getDSI();
        if (dSIMedia == null) {
            this.vc.logger.dsi.log(10000, 132377, (Object)"[MC Video]");
            return;
        }
        this.vc.logger.dsi.log(10000000, 132378, (Object)"[MC Video]", l);
        try {
            dSIMedia.requestDetailInfo(l);
        }
        catch (Exception exception) {
            this.vc.logger.dsi.log(10000, 132379, (Object)"[MC Video]", l, (Throwable)exception);
        }
    }

    public void denyTempPMLRequest() {
        this.vc.logger.dsi.log(10000000, "%1.denyTempPMLRequest()", (Object)LABEL);
        try {
            this.vc.getDSI().denyTempPMLRequest();
        }
        catch (Exception exception) {
            this.vc.logger.dsi.log(10000, "%1.denyTempPMLRequest() failed!", (Object)LABEL, (Throwable)exception);
        }
    }
}

