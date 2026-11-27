/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast.asia;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.tghu.media.app.tvbroadcast.asia.TVAsia;

public class Autostore
implements ButtonListener {
    private static final int ENTER_AUTOSTORE = 1;
    private static final int DONT_ENTER_AUTOSTORE = 0;
    private final TVAsia tv;

    Autostore(TVAsia tVAsia) {
        this.tv = tVAsia;
        this.tv.mmb.tvListUpdateButton.setButtonListener(this);
        this.tv.mmb.tvUpdateAbortButton.setButtonListener(this);
    }

    public void keyTyped(int n) {
        this.tv.logger.hmi.log(10000000, "BrowseListUpdate.keyTyped( %1 )", (long)n);
        switch (n) {
            case 20309: {
                this.showAutostore();
                this.tv.dsi.startAutostore();
                break;
            }
            case 20310: {
                this.tv.dsi.stopAutostore();
                this.hideAutostore();
                break;
            }
            default: {
                this.tv.logger.hmi.log(10000, "BrowseListUpdate.keyTyped( %1 ): Unknwon model!", (long)n);
            }
        }
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void abortAutostore() {
    }

    public void updateAutostoreRunning(boolean bl) {
        if (!bl) {
            this.hideAutostore();
        }
    }

    private void showAutostore() {
        this.tv.mmb.tvAutostoreEnterChoice.setValue(1);
        this.tv.mmb.tvListUpdateButton.fireEvent(0);
    }

    private void hideAutostore() {
        this.tv.mmb.tvAutostoreEnterChoice.setValue(0);
        this.tv.mmb.tvUpdateAbortButton.fireEvent(0);
    }
}

