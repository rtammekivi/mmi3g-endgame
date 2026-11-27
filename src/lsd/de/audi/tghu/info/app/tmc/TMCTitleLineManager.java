/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysApp;
import de.audi.tghu.info.app.tmc.TMCConst;

public class TMCTitleLineManager {
    static final int NO_ICON = 0;
    static final int TMC = 1;
    static final int NO_TMC = 2;
    private int tmcAvailable = -1;
    private boolean drgActive = false;
    private LogChannel logCh;
    private boolean isNarVariant = false;

    public TMCTitleLineManager(LogChannel logChannel) {
        this.logCh = logChannel;
        this.isNarVariant = TMCConst.isNarVariant();
        SysApp.getInstance().getModelBank().tmcTitleChoice.setValue(0);
    }

    public void tmcAvailabilityChanged(int n) {
        this.logCh.log(10000000, "[TMCTitleLineManager#tmcAvailabilityChanged] Called, availability: %1", (long)n);
        this.tmcAvailable = n;
        this.setTitleLineIconId();
    }

    public void tmcDRGStatusChanged(boolean bl) {
        this.logCh.log(10000000, 328340, bl);
        this.drgActive = bl;
        this.setTitleLineIconId();
    }

    private void setTitleLineIconId() {
        if (this.isNarVariant) {
            this.logCh.log(10000000, "[TMCTitleLineManager#setTitleLineIconId] NAR variant.");
            this.setTitleLineIconIdForNAR();
        } else {
            this.logCh.log(10000000, "[TMCTitleLineManager#setTitleLineIconId] European variant.");
            this.setTitleLineIconIdForEurope();
        }
    }

    private void setTitleLineIconIdForNAR() {
        this.logCh.log(10000000, "[TMCTitleLineManager#setTitleLineIconIdForNAR] Called.");
        int n = 0;
        switch (this.tmcAvailable) {
            case 3: {
                this.logCh.log(10000000, "[TMCTitleLineManager#setTitleLineIconIdForNAR] TMC_AVAILABLE_AND_VALID, set TMC icon.");
                n = 1;
                break;
            }
            case 5: {
                this.logCh.log(10000000, "[TMCTitleLineManager#setTitleLineIconIdForNAR] TMC_AVAILABLE_NOT_VALID, set TMC-not-available-icon.");
                n = 0;
                break;
            }
            case 4: {
                this.logCh.log(10000000, "[TMCTitleLineManager#setTitleLineIconIdForNAR] TMC_NOT_AVAILABLE, set TMC-not-available-icon.");
                n = 2;
                break;
            }
            case 6: {
                this.logCh.log(10000000, "[TMCTitleLineManager#setTitleLineIconIdForNAR] TMC_NOT_AVAILABLE, show no TMC icon.");
                n = 0;
                break;
            }
            default: {
                this.logCh.log(10000000, "[TMCTitleLineManager#setTitleLineIconIdForNAR] Unhandled status.");
            }
        }
        SysApp.getInstance().getModelBank().tmcTitleChoice.setValue(n);
    }

    private void setTitleLineIconIdForEurope() {
        int n = 0;
        this.logCh.log(10000000, "[TMCTitleLineManager#setTitleLineIconIdForEurope] Called.");
        if (!this.drgActive) {
            this.logCh.log(10000000, "[TMCTitleLineManager#setTitleLineIconIdForEurope] DRG is not active, set no TMC icon.");
            n = 0;
        } else {
            switch (this.tmcAvailable) {
                case 2: {
                    this.logCh.log(10000000, "[TMCTitleLineManager#setTitleLineIconIdForEurope] TMC_AVAILABLE_AND_VALID, set TMC icon.");
                    n = 1;
                    break;
                }
                case 1: {
                    this.logCh.log(10000000, "[TMCTitleLineManager#setTitleLineIconIdForEurope] TMC_AVAILABLE_NOT_VALID, set TMC-not-available-icon.");
                    n = 2;
                    break;
                }
                case 0: {
                    this.logCh.log(10000000, "[TMCTitleLineManager#setTitleLineIconIdForEurope] TMC_NOT_AVAILABLE, set TMC-not-available-icon.");
                    n = 2;
                    break;
                }
                default: {
                    this.logCh.log(10000000, "[TMCTitleLineManager#setTitleLineIconIdForEurope] Unhandled status.");
                }
            }
        }
        SysApp.getInstance().getModelBank().tmcTitleChoice.setValue(n);
    }

    public int getTitleLineIconId() {
        return SysApp.getInstance().getModelBank().tmcTitleChoice.getValue();
    }

    public void setNarVariantFlag(boolean bl) {
        this.isNarVariant = bl;
    }
}

