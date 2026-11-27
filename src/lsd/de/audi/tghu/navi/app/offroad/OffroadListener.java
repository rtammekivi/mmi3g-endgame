/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.offroad;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.offroad.OffroadWPListener;

public class OffroadListener
implements ButtonListener,
ListListener,
SpellerListener {
    private NaviModelBank modelBank = Navigation.getModelBank();
    private static LogChannel logChannel;

    public OffroadListener() {
        logChannel = Navigation.getLogChannel();
        logChannel.log(10000000, 263453);
    }

    public void keyTyped(int n) {
        logChannel.log(10000000, 263454);
        CommandList commandList = null;
        switch (n) {
            case 40392: {
                RouteManager.getInstance().initializeRoute(1, OffroadWPListener.getEmptyOffroadTour());
                RouteManager.getInstance().switchCurrentRouteType(1);
                this.modelBank.navOffrStatusChoice.setValue(1);
                break;
            }
            case 40393: {
                this.modelBank.navOffrStatusChoice.setValue(0);
                RouteManager.getInstance().switchCurrentRouteType(0);
                break;
            }
            default: {
                logChannel.log(10000, 263455);
            }
        }
        if (commandList != null) {
            commandList.execute("OffroadListener.keyTyped");
        }
        Navigation.fireModelEvent(n);
        logChannel.log(10000000, 263456);
    }

    public void keyPressed(int n) {
        logChannel.log(10000000, 263457);
    }

    public void keyReleased(int n) {
        logChannel.log(10000000, 263458);
    }

    public void itemFocused(int n, int n2, int n3) {
        logChannel.log(10000000, 263459);
    }

    public void itemReleased(int n, int n2, int n3) {
        logChannel.log(10000000, 263460);
    }

    public void itemSelected(int n, int n2, int n3) {
        logChannel.log(10000000, 263461);
    }

    public void textChanged(int n, String string) {
        logChannel.log(10000000, 263462);
    }

    public void commandPressed(int n, int n2) {
        logChannel.log(10000000, 263463);
    }
}

