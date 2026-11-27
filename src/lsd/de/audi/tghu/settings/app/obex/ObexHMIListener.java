/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.obex;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.obex.AuthenticationCommand;
import de.audi.tghu.settings.app.obex.ObexApplication;
import de.audi.tghu.settings.app.obex.ObexHMIApplication;

public class ObexHMIListener
implements ButtonListener,
SpellerListener {
    private LogChannel logCh;
    private ObexApplication obexApp;
    private ObexHMIApplication obexHMIApp;
    private SettingsModelBank models;

    public ObexHMIListener(LogChannel logChannel, ObexApplication obexApplication, ObexHMIApplication obexHMIApplication) {
        this.logCh = logChannel;
        this.logCh.log(10000000, 721918);
        this.obexApp = obexApplication;
        this.obexHMIApp = obexHMIApplication;
        this.models = ModelAccess.getModels();
        this.initializeModels();
    }

    private void initializeModels() {
        this.models.obexPwdAcceptButton.setButtonListener(this);
        this.models.obexPwdRejectButton.setButtonListener(this);
        this.models.obexPwdSpeller.setSpellerListener(this);
        this.models.obexPwdSpeller.setMaxLength(128);
        this.models.obexUserSpeller.setSpellerListener(this);
        this.models.obexUserSpeller.setMaxLength(128);
    }

    public void keyPressed(int n) {
        this.logCh.log(10000000, 721919, (long)n);
    }

    public void keyReleased(int n) {
        this.logCh.log(10000000, 721920, (long)n);
    }

    public void keyTyped(int n) {
        this.logCh.log(10000000, 721921, (long)n);
        switch (n) {
            case 110085: {
                this.logCh.log(10000000, 721922, this.obexApp.isUserIdRequired());
                this.models.obexAuthenticationStateChoice.setValue(0);
                this.models.obexAuthenticationStateChoice.setStatus(0);
                this.models.obexUserSpeller.setStatus(1);
                this.models.obexPwdSpeller.setStatus(1);
                this.models.obexUserSpeller.setText("");
                this.models.obexPwdSpeller.setText("");
                if (this.obexApp.isUserIdRequired()) {
                    this.logCh.log(10000000, 721923);
                    this.models.obexOnlyPwdRequiredChoice.setValue(0);
                } else {
                    this.logCh.log(10000000, 721924);
                    this.models.obexOnlyPwdRequiredChoice.setValue(1);
                }
                this.models.obexPwdAcceptButton.fireEvent(0);
                break;
            }
            case 110086: {
                this.models.obexUserSpeller.setStatus(1);
                this.models.obexPwdSpeller.setStatus(1);
                this.logCh.log(10000000, 721925);
                AuthenticationCommand.createAuthenticationCommand(this.obexApp, this.logCh, "", "", "");
                this.models.obexPwdRejectButton.fireEvent(0);
                break;
            }
            case 110087: {
                this.logCh.log(10000000, 721926, (Object)this.models.obexUserSpeller.getText());
                this.obexApp.setUserName(this.models.obexUserSpeller.getText());
                this.models.obexUserSpeller.fireEvent(0);
                break;
            }
            case 110084: {
                this.logCh.log(10000000, 721927, (Object)this.models.obexPwdSpeller.getText());
                this.obexApp.setPassword(this.models.obexPwdSpeller.getText());
                AuthenticationCommand.createAuthenticationCommand(this.obexApp, this.logCh, this.obexApp.getService(), this.obexApp.getUserName(), this.obexApp.getPassword());
                this.models.obexPwdSpeller.setStatus(0);
                this.models.obexPwdSpeller.fireEvent(0);
                break;
            }
            default: {
                this.logCh.log(10000000, 721928, (long)n);
            }
        }
    }

    public void commandPressed(int n, int n2) {
        this.logCh.log(10000000, 721929, (long)n, (long)n2);
    }

    public void textChanged(int n, String string) {
        this.logCh.log(10000000, 721930, (Object)string, (long)n);
    }
}

