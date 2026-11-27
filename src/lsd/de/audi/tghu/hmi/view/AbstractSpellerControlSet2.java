/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.i18n.I18NTarget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.WidgetConstants;

public abstract class AbstractSpellerControlSet2
implements WidgetConstants {
    private static String charSetPath = null;
    protected boolean[] enabled;
    protected int exitType = 0;
    protected int highlighted = -1;
    protected int characterSet = 0;
    protected HMITerminalImpl terminal;
    protected int language = -1;
    protected String countryAbbreviation = null;
    protected String[][] controlSetLabels = new String[I18NTarget.LANGUAGES.length][];
    protected String[] currentControlSetLabels = null;
    protected static int[] loadedControlSets = new int[2];

    public AbstractSpellerControlSet2() {
        charSetPath = System.getProperty("SpellerCharacterSetPath");
        if (charSetPath == null) {
            AbstractWidget.logChannel.log(1000, "AbstractSpellerControlSet2#constructor no path to speller control set found - can't find control set labels for speller");
        }
    }

    public void setExitType(int n) {
        this.exitType = n;
    }

    public int getExitType() {
        return this.exitType;
    }

    public void setCharSet(int n) {
        this.characterSet = n;
    }

    public void setLanguage(int n) {
        this.language = n;
    }

    public void setCountry(String string) {
        this.countryAbbreviation = string;
    }

    protected abstract String[] loadControlSetLabels(int var1);
}

