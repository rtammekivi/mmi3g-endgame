/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.DiagnosisApplication;
import de.audi.tghu.settings.app.AppSettings;
import org.dsi.ifc.diaghmiattribs.UnitTypes;

public class DiagnosisHandler
implements DiagnosisApplication {
    private AppSettings settingsApp;

    public DiagnosisHandler(AppSettings appSettings) {
        this.settingsApp = appSettings;
        Framework.getDiagnosisApp().addDiagnosisApplication(9, this);
    }

    public void performAction(int n, Object object) {
        switch (n) {
            case 8: {
                UnitTypes unitTypes = (UnitTypes)object;
                this.setClockFormat(unitTypes.clockFormat);
                this.setConsumptionUnit(unitTypes.consumptionUnit);
                this.setDateFormat(unitTypes.dateFormat);
                this.setDistanceSpeedUnit(unitTypes.distanceSpeedUnit);
                this.setPressureUnit(unitTypes.pressureUnit);
                this.setTemperature(unitTypes.temperatureUnit);
                this.setVolumeUnit(unitTypes.volumeUnit);
                break;
            }
        }
    }

    public void performAction(int n, int n2) {
    }

    private void setClockFormat(int n) {
    }

    private void setConsumptionUnit(int n) {
        switch (n) {
            case 3: {
                this.settingsApp.itemSelected(110129, 3, 0);
                break;
            }
            case 2: {
                this.settingsApp.itemSelected(110129, 2, 0);
                break;
            }
            case 0: {
                this.settingsApp.itemSelected(110129, 1, 0);
                break;
            }
            case 1: {
                this.settingsApp.itemSelected(110129, 0, 0);
                break;
            }
            default:
        }
    }

    private void setDateFormat(int n) {
        switch (n) {
            case 0: {
                this.settingsApp.itemSelected(110126, 0, 0);
                break;
            }
            case 1: {
                this.settingsApp.itemSelected(110126, 1, 0);
                break;
            }
            default:
        }
    }

    private void setDistanceSpeedUnit(int n) {
        switch (n) {
            case 0: {
                this.settingsApp.itemSelected(110131, 0, 0);
                this.settingsApp.itemSelected(110135, 0, 0);
                break;
            }
            case 1: {
                this.settingsApp.itemSelected(110131, 1, 0);
                this.settingsApp.itemSelected(110135, 1, 0);
                break;
            }
            default:
        }
    }

    private void setPressureUnit(int n) {
        switch (n) {
            case 0: {
                this.settingsApp.itemSelected(110133, 0, 0);
                break;
            }
            case 1: {
                this.settingsApp.itemSelected(110133, 1, 0);
                break;
            }
            default:
        }
    }

    private void setTemperature(int n) {
        switch (n) {
            case 0: {
                this.settingsApp.itemSelected(110137, 0, 0);
                break;
            }
            case 1: {
                this.settingsApp.itemSelected(110137, 1, 0);
                break;
            }
            default:
        }
    }

    private void setVolumeUnit(int n) {
        switch (n) {
            case 1: {
                this.settingsApp.itemSelected(110139, 2, 0);
                break;
            }
            case 2: {
                this.settingsApp.itemSelected(110139, 1, 0);
                break;
            }
            case 0: {
                this.settingsApp.itemSelected(110139, 0, 0);
                break;
            }
            default:
        }
    }
}

