/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.ie;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.tghu.data.exchange.PasswordStore;
import de.audi.tghu.settings.app.AppSettings;
import de.audi.tghu.settings.app.SettingsModelBank;

public class ExportPasswordHandler
implements ButtonListener,
SpellerListener {
    private final AppSettings app;
    private final SettingsModelBank smb;

    public ExportPasswordHandler(AppSettings appSettings) {
        this.app = appSettings;
        this.smb = appSettings.modelPool;
        this.smb.encryptPasswordButton.setButtonListener(this);
        this.smb.encryptPasswordSpeller.setSpellerListener(this);
        this.smb.encryptPasswordSpeller.setMinLength(4);
        this.smb.encryptPasswordSpeller.setMaxLength(8);
    }

    public void keyTyped(int n) {
        this.app.logSettingsHMI.log(10000000, 721902, (long)n);
        if (n == 110157) {
            this.smb.encryptPasswordSpeller.clear();
            this.smb.encryptPasswordButton.fireEvent(0);
        }
    }

    public void textChanged(int n, String string) {
        this.app.logSettingsHMI.log(10000000, 721903, (Object)string, (long)n);
        this.smb.encryptPasswordSpeller.fireEvent(0);
        PasswordStore passwordStore = new PasswordStore(Framework.getStorageManager(), this.app.logSettingsMain);
        passwordStore.setPassword(string);
    }

    public void commandPressed(int n, int n2) {
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }
}

