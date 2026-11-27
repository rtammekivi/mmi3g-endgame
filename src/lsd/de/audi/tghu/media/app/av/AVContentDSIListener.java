/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.av;

import de.audi.tghu.media.app.av.AVContent;

public class AVContentDSIListener {
    private static final short[] notifications = new short[]{15, 16, 4, 1, 7};
    private final AVContent av;

    AVContentDSIListener(AVContent aVContent) {
        this.av = aVContent;
    }

    public short[] getNotifications() {
        return notifications;
    }

    void updateSelectedSource(int n) {
        this.av.setActiveSource(n);
    }

    void updateAV1Norm(int n) {
        boolean bl = n == 2;
        this.av.mediaPlayer.getDisplayManager().setNTSCMode((byte)2, bl);
        this.av.settings.updateAVNorm(1, n);
    }

    void updateAV2Norm(int n) {
        boolean bl = n == 2;
        this.av.mediaPlayer.getDisplayManager().setNTSCMode((byte)3, bl);
        this.av.settings.updateAVNorm(2, n);
    }

    void updateVideoFormat(int n) {
        int n2 = this.av.getActiveSource();
        switch (n2) {
            case 1: 
            case 2: {
                this.av.settings.updateVideoFormat(n2, n);
                break;
            }
            default: {
                this.av.logger.av.log(10000000, 131499, (long)n, (long)this.av.getActiveSource());
            }
        }
    }
}

