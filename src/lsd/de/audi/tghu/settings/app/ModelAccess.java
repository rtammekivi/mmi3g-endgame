/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.settings.app.SettingsModelBank;

public class ModelAccess {
    private static SettingsModelBank models;
    private static final LogChannel BT_MODELS_LOG;

    public static SettingsModelBank getModels() {
        return models;
    }

    public static void setModels(SettingsModelBank settingsModelBank) {
        models = settingsModelBank;
    }

    public static HMIModel getModel(int n) {
        return models.getModel(n);
    }

    public static void setBtDeviceLabel(String string, String string2) {
        BT_MODELS_LOG.log(10000000, 721018, (Object)string, (Object)string2);
        if (string != null && !string.equals("")) {
            ModelAccess.models.btDeviceLabel.setText(string);
        } else {
            ModelAccess.models.btDeviceLabel.setText(string2);
        }
    }

    public static void setBtBondingStateChoiceToError() {
        BT_MODELS_LOG.log(10000000, 721019);
        ModelAccess.models.btBondingStateChoice.setValue(-1);
        ModelAccess.models.btBondingStateChoice.setStatus(2);
    }

    public static void setBtConnectStateChoiceToError() {
        BT_MODELS_LOG.log(10000000, 721020);
        ModelAccess.models.btConnectStateChoice.setValue(-1);
        ModelAccess.models.btConnectStateChoice.setStatus(2);
    }

    public static void setBtExternalUpgradeStateChoiceToError() {
        BT_MODELS_LOG.log(10000000, 721021);
        ModelAccess.models.btExternalUpgradeStateChoiceChoice.setValue(-1);
        ModelAccess.models.btExternalUpgradeStateChoiceChoice.setStatus(2);
    }

    public static void setBtExternalUpgradeStateChoiceToError2() {
        BT_MODELS_LOG.log(10000000, 721022);
        ModelAccess.models.btExternalUpgradeStateChoiceChoice.setStatus(2);
        ModelAccess.models.btExternalUpgradeStateChoiceChoice.setValue(1);
    }

    public static void setBtSearchStateChoiceToError() {
        BT_MODELS_LOG.log(10000000, 721023);
        ModelAccess.models.btSearchStateChoice.setValue(-1);
        ModelAccess.models.btSearchStateChoice.setStatus(2);
    }

    public static void setBtBondingStateChoiceToOk() {
        BT_MODELS_LOG.log(10000000, 721024);
        ModelAccess.models.btBondingStateChoice.setValue(-1);
        ModelAccess.models.btBondingStateChoice.setStatus(1);
    }

    public static void setBtConnectStateChoiceToOk() {
        BT_MODELS_LOG.log(10000000, 721025);
        ModelAccess.models.btConnectStateChoice.setValue(-1);
        ModelAccess.models.btConnectStateChoice.setStatus(1);
    }

    public static void setBtSearchStateChoiceToOk() {
        BT_MODELS_LOG.log(10000000, 721026);
        ModelAccess.models.btSearchStateChoice.setValue(-1);
        ModelAccess.models.btSearchStateChoice.setStatus(1);
    }

    public static void setBtExternalUpgradeChoiceToOk() {
        BT_MODELS_LOG.log(10000000, 721027);
        ModelAccess.models.btExternalUpgradeStateChoiceChoice.setValue(-1);
        ModelAccess.models.btExternalUpgradeStateChoiceChoice.setStatus(1);
    }

    public static void setBtBondingStateChoiceToWaiting() {
        BT_MODELS_LOG.log(10000000, 721028);
        ModelAccess.models.btBondingStateChoice.setValue(0);
        ModelAccess.models.btBondingStateChoice.setStatus(0);
    }

    public static void setBtConnectStateChoiceToWaiting() {
        BT_MODELS_LOG.log(10000000, 721029);
        ModelAccess.models.btConnectStateChoice.setValue(0);
        ModelAccess.models.btConnectStateChoice.setStatus(0);
    }

    public static void setBtSearchStateChoiceToWaiting() {
        BT_MODELS_LOG.log(10000000, 721030);
        ModelAccess.models.btSearchStateChoice.setValue(0);
        ModelAccess.models.btSearchStateChoice.setStatus(0);
    }

    public static void setBtSearchStateChoiceToWaiting2() {
        BT_MODELS_LOG.log(10000000, 721031);
        ModelAccess.models.btSearchStateChoice.setStatus(0);
        ModelAccess.models.btSearchStateChoice.setValue(0);
    }

    public static void setBtExternalUpgradeStateChoiceToWaiting() {
        BT_MODELS_LOG.log(10000000, 721032);
        ModelAccess.models.btExternalUpgradeStateChoiceChoice.setValue(0);
        ModelAccess.models.btExternalUpgradeStateChoiceChoice.setStatus(0);
    }

    public static void setBtBondingStateChoiceToOk2() {
        BT_MODELS_LOG.log(10000000, 721033);
        ModelAccess.models.btBondingStateChoice.setValue(1);
        ModelAccess.models.btBondingStateChoice.setStatus(1);
    }

    public static void setBtConnectStateChoiceToOk2() {
        BT_MODELS_LOG.log(10000000, 721034);
        ModelAccess.models.btConnectStateChoice.setValue(1);
        ModelAccess.models.btConnectStateChoice.setStatus(1);
    }

    public static void setBtExternalUpgradeStateChoiceToOk2() {
        BT_MODELS_LOG.log(10000000, 721035);
        ModelAccess.models.btExternalUpgradeStateChoiceChoice.setValue(1);
        ModelAccess.models.btExternalUpgradeStateChoiceChoice.setStatus(1);
    }

    public static void setBtExternalUpgradeStateChoiceToOk4() {
        BT_MODELS_LOG.log(10000000, 721036);
        ModelAccess.models.btExternalUpgradeStateChoiceChoice.setStatus(1);
        ModelAccess.models.btExternalUpgradeStateChoiceChoice.setValue(1);
    }

    public static void setBtSearchStateChoiceToOk2() {
        BT_MODELS_LOG.log(10000000, 721037);
        ModelAccess.models.btSearchStateChoice.setValue(1);
        ModelAccess.models.btSearchStateChoice.setStatus(1);
    }

    public static void setBtBondingStateChoiceToOk3() {
        BT_MODELS_LOG.log(10000000, 721038);
        ModelAccess.models.btBondingStateChoice.setValue(0);
        ModelAccess.models.btBondingStateChoice.setStatus(1);
    }

    public static void setBtConnectStateChoiceToOk3() {
        BT_MODELS_LOG.log(10000000, 721039);
        ModelAccess.models.btConnectStateChoice.setValue(0);
        ModelAccess.models.btConnectStateChoice.setStatus(1);
    }

    public static void setBtSearchStateChoiceToOk3() {
        BT_MODELS_LOG.log(10000000, 721040);
        ModelAccess.models.btSearchStateChoice.setValue(0);
        ModelAccess.models.btSearchStateChoice.setStatus(1);
    }

    public static void deleteHistoryForSpeedScreen() {
        BT_MODELS_LOG.log(10000000, 721041);
        ModelAccess.models.btSpeedHistoryChoice.setValue(0);
    }

    public static void createHistoryForSpeedScreen() {
        BT_MODELS_LOG.log(10000000, 721041);
        ModelAccess.models.btSpeedHistoryChoice.setValue(1);
    }

    static {
        BT_MODELS_LOG = Framework.getLogChannel("App.Bluetooth.Models");
    }
}

