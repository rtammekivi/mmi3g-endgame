/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.guidance;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.log.LogChannel;
import de.audi.atip.metrics.Distance;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.RGDetourRemoveCommand;
import de.audi.tghu.navi.app.command.RGDetourSetCommand;
import de.audi.tghu.navi.app.util.Util;

public class DetourHandler
implements ChoiceListener,
RangeListener {
    private static final int CLICKS_MIN = 0;
    private static final int CLICKS_MAX = 29;
    private static final float KM_TO_MILES = 1.609344f;
    private final LogChannel logChannel = Navigation.getLogChannel();
    private NaviModelBank modelBank = Navigation.getModelBank();
    private static DetourHandler instance;
    private int clicks;

    private DetourHandler() {
        this.setListeners();
    }

    public static DetourHandler getInstance() {
        if (instance == null) {
            instance = new DetourHandler();
        }
        return instance;
    }

    private final void setListeners() {
        this.modelBank.navRpMainBlockChoice.setChoiceListener(this);
        this.modelBank.navRpMainBlockButton.setButtonListener(this);
        this.modelBank.navRpBlockDdsRange.setRangeListener(this);
        this.modelBank.navRpBlockDdsRange.setLimits(-1, 1, 1);
    }

    public void unitsChanged() {
        this.logChannel.log(10000000, 262292);
        this.refreshDistanceTextfield();
    }

    public void updateRgBlockActive(boolean bl) {
        this.logChannel.log(10000000, 262293, bl);
        this.modelBank.navRpMainBlockChoice.setValue(bl ? 1 : 0);
    }

    public void updateRgActive(boolean bl) {
        this.logChannel.log(10000000, 262294, bl);
        if (!bl && this.modelBank.navRpMainBlockChoice.getValue() == 1) {
            this.removeDetour();
        }
    }

    private void resetDetour() {
        this.clicks = 0;
        this.refreshDistanceTextfield();
    }

    private void refreshDistanceTextfield() {
        String string = Util.formatDistance(this.getDetourLength(), 3);
        this.modelBank.navRpBlockDistanceTextfield.setText1(string);
    }

    private void setDetour() {
        int n = this.getDetourLength();
        this.logChannel.log(10000000, 262295, (long)n);
        if (n > 0) {
            CommandList commandList = new CommandList(1);
            commandList.add(new RGDetourSetCommand(n));
            commandList.execute("DetourHandler#setDetour");
        }
    }

    private void removeDetour() {
        this.logChannel.log(10000000, 262296);
        CommandList commandList = new CommandList(1);
        commandList.add(new RGDetourRemoveCommand());
        commandList.execute("DetourHandler#removeDetour");
    }

    private int getDetourLength() {
        this.checkClicks();
        int n = 0;
        if (this.clicks < 10) {
            n = this.clicks * 100;
        } else {
            n = (this.clicks - 10 + 1) * 1000;
        }
        if (Distance.getSystemUnit() == 2) {
            n = (int)((float)n * 1.609344f);
        }
        return n;
    }

    private void checkClicks() {
        if (this.clicks < 0) {
            this.clicks = 0;
        }
        if (this.clicks > 29) {
            this.clicks = 29;
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        if (n == 40502) {
            this.removeDetour();
        }
    }

    public void increment(int n, int n2) {
        if (n == 40602) {
            ++this.clicks;
            this.refreshDistanceTextfield();
        }
    }

    public void decrement(int n, int n2) {
        if (n == 40602) {
            --this.clicks;
            this.refreshDistanceTextfield();
        }
    }

    public void keyTyped(int n) {
        if (n == 40502) {
            this.resetDetour();
            Navigation.fireModelEvent(n);
        } else if (n == 40602) {
            this.setDetour();
            Navigation.fireModelEvent(n);
        }
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }
}

