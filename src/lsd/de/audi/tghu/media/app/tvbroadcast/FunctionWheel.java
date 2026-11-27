/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.tghu.media.app.tvbroadcast.TVContent;
import org.dsi.ifc.tvtuner.ProgramInfo;

public class FunctionWheel
implements ButtonListener,
RangeListener {
    private final TVContent tv;

    FunctionWheel(TVContent tVContent) {
        this.tv = tVContent;
        this.tv.modelBank.tvNextStationButton.setButtonListener(this);
        this.tv.modelBank.tvPrevStationButton.setButtonListener(this);
        this.tv.modelBank.tvEpgButton.setButtonListener(this);
        this.tv.modelBank.tvTeletextButton.setButtonListener(this);
        this.tv.modelBank.tvChangeChannelRange.setRangeListener(this);
        this.tv.modelBank.tvTeletextButtonAvailableChoice.setStatus(1);
        this.tv.modelBank.tvActiveChannelLabel.setText("");
        this.tv.modelBank.tvActiveStationLabel.setText("");
    }

    void update(ProgramInfo programInfo) {
        String string;
        try {
            string = programInfo.channelName.replace('_', '\n');
        }
        catch (NullPointerException nullPointerException) {
            string = "";
        }
        this.tv.modelBank.tvActiveChannelLabel.setText(string);
        this.tv.modelBank.tvActiveStationLabel.setText(programInfo.serviceInfo.name);
    }

    public void decrement(int n, int n2) {
        this.tv.dsi.selectPreviousStation(1);
    }

    public void increment(int n, int n2) {
        this.tv.dsi.selectNextStation(1);
    }

    public void keyTyped(int n) {
        switch (n) {
            case 20197: {
                this.tv.dsi.selectNextStation(2);
                break;
            }
            case 20201: {
                this.tv.dsi.selectPreviousStation(2);
                break;
            }
            case 20191: {
                this.tv.modelBank.tvEpgButton.fireEvent(0);
                break;
            }
            case 20212: {
                this.tv.modelBank.tvTeletextButton.fireEvent(0);
                break;
            }
            case 20187: {
                boolean bl = this.tv.modelBank.tvChangeChannelRange.getPressed();
                this.tv.modelBank.tvChangeChannelRange.setPressed(!bl);
                break;
            }
            default: {
                this.tv.logger.hmi.log(10000, 132157, (long)n);
            }
        }
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }
}

