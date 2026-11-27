/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.HandleMapReadyCommand;

public class NavigationStartup {
    public static final int STARTUP_DEFAULT = 0;
    public static final int STARTUP_IN_GLOBE = 1;
    public static final int STARTUP_IN_MAP = 2;
    private static NavigationStartup navigationStartup;
    private ChoiceModelApp showMapDefaultChoice;

    private NavigationStartup() {
        this.showMapDefaultChoice = Navigation.getModelBank().showMapDefaultChoice;
        this.setStartupTo(0);
    }

    public static NavigationStartup getInstance() {
        if (navigationStartup == null) {
            navigationStartup = new NavigationStartup();
        }
        return navigationStartup;
    }

    public void setStartupTo(int n) {
        Navigation.getLogChannel().log(10000000, "NavigationStartup#setStartupTo( %1 )", (long)n);
        this.showMapDefaultChoice.setValue(n);
    }

    public boolean isLastmodeMap() {
        return false;
    }

    public void persistLastmodeMap(boolean bl) {
        Navigation.getLogChannel().log(10000000, "NavigationStartup#persistLastmodeMap( %1 )", bl);
    }

    public CommandList evaluateLastmodeMap() {
        CommandList commandList = null;
        boolean bl = this.isLastmodeMap();
        Navigation.getLogChannel().log(1000000, "NavigationStartup#evaluateLastmodeMap() - lastmodeMap: %1", bl);
        if (bl) {
            this.setStartupTo(2);
            commandList = new CommandList();
            commandList.add(new HandleMapReadyCommand());
        }
        return commandList;
    }
}

