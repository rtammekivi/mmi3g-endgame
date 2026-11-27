/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app;

import de.audi.atip.interapp.AsiaHMILanguageService;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.settings.app.LanguageProcessor;

public class AsiaNaviListener
implements AsiaHMILanguageService {
    private LogChannel log;
    private LanguageProcessor languageProcessor;

    public AsiaNaviListener(LanguageProcessor languageProcessor, LogChannel logChannel) {
        this.languageProcessor = languageProcessor;
        this.log = logChannel;
    }

    public void updateAvailableLanguages(String[] stringArray, int n) {
        this.log.log(10000000, 721042, (Object)stringArray);
        this.languageProcessor.naviListener.updateAvailableLanguages(stringArray, n);
    }

    public void updateLanguage(String string, int n) {
        this.log.log(10000000, 721043, (Object)string);
        this.languageProcessor.naviListener.updateLanguage(string, n);
    }
}

