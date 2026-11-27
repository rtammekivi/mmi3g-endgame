/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.diag;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.DiagnosisApplication;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.diag.DiagnosisApp;
import de.audi.tghu.power.PowerManagerImpl;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribs;
import org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribsListener;
import org.dsi.ifc.diaghmiattribs.UnitTypes;

public class DiagnosisDSIHandler
implements DSIDiagHMIAttribsListener {
    private DSIDiagHMIAttribs diagDSI;
    private DiagnosisApp app;
    private LogChannel logDSI = Framework.getLogChannel("Fw.Diagnosis.DSI");
    private static final int TEST_PICTURE_POPUP_ID = 11;
    private boolean diagnosisSessionActive = false;

    DiagnosisDSIHandler() {
    }

    public void asyncException(int n, String string, int n2) {
        this.logDSI.log(10000, 2032064, (Object)string, (long)n, (long)n2);
    }

    public void setDiagnosisDSI(DSIDiagHMIAttribs dSIDiagHMIAttribs) {
        this.diagDSI = dSIDiagHMIAttribs;
        if (this.diagDSI != null) {
            try {
                this.diagDSI.setNotification(new short[]{2, 8, 5, 3, 7, 6, 11, 1, 10, 4, 9, 13, 12}, (DSIListener)this);
            }
            catch (DSIFatalException dSIFatalException) {
                this.logDSI.log(10000, 2032065);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logDSI.log(1000, 2032065);
            }
        }
    }

    public void updateDeleteMemory(int n, int n2) {
        if (n2 == 1) {
            this.logDSI.log(10000000, 2032066, (long)n);
            switch (n) {
                case 2: {
                    Framework.getMessageDistributor().sendMessage(33);
                    Framework.getMessageDistributor().sendMessage(36);
                    Framework.getMessageDistributor().sendMessage(31);
                    break;
                }
                case 5: {
                    Framework.getMessageDistributor().sendMessage(30);
                    Framework.getMessageDistributor().sendMessage(39);
                    Framework.getMessageDistributor().sendMessage(40);
                    break;
                }
                case 3: {
                    Framework.getMessageDistributor().sendMessage(26);
                    Framework.getMessageDistributor().sendMessage(27);
                    break;
                }
                case 1: {
                    Framework.getMessageDistributor().sendMessage(32);
                    break;
                }
                case 4: {
                    Framework.getMessageDistributor().sendMessage(28);
                    break;
                }
                case 6: {
                    Framework.getMessageDistributor().sendMessage(33);
                    Framework.getMessageDistributor().sendMessage(23);
                    Framework.getMessageDistributor().sendMessage(25);
                    Framework.getMessageDistributor().sendMessage(26);
                    Framework.getMessageDistributor().sendMessage(27);
                    Framework.getMessageDistributor().sendMessage(31);
                    Framework.getMessageDistributor().sendMessage(28);
                    Framework.getMessageDistributor().sendMessage(29);
                    Framework.getMessageDistributor().sendMessage(32);
                    Framework.getMessageDistributor().sendMessage(30);
                    Framework.getMessageDistributor().sendMessage(39);
                    Framework.getMessageDistributor().sendMessage(40);
                    break;
                }
                default:
            }
        }
    }

    public void updateDiagnosticMode(int n, int n2) {
        if (n2 == 1) {
            this.logDSI.log(10000000, 2032067, (long)n);
            if (n == 0) {
                this.diagnosisSessionActive = true;
                Framework.getMessageDistributor().sendMessage(43);
            } else {
                this.diagnosisSessionActive = false;
                Framework.getMessageDistributor().sendMessage(44);
            }
        }
    }

    public void updateEngineeringMenuState(int n, int n2) {
        if (n2 == 1) {
            if (n == 0) {
                Framework.getSysApp().getModelBank().greenEngineeringModeChoice.setValue(1);
                this.app.storeEngState(1);
            } else {
                Framework.getSysApp().getModelBank().greenEngineeringModeChoice.setValue(0);
                this.app.storeEngState(0);
            }
            return;
        }
    }

    public void updateHMIState(int n, int n2) {
        if (n2 == 1) {
            this.logDSI.log(10000000, 2032068, (long)n);
            switch (n) {
                case 1: {
                    ((PowerManagerImpl)Framework.getPowerManager()).setCurrentPowerState(1);
                    break;
                }
                default: {
                    ((PowerManagerImpl)Framework.getPowerManager()).setCurrentPowerState(3);
                }
            }
        }
    }

    public void updatePopUpFlag(int n, int n2) {
        if (n2 == 1) {
            this.logDSI.log(1000000, 2032069, (long)n);
            Framework.getMessageDistributor().sendMessage(2);
            return;
        }
    }

    public void updateSourceSwitch(int n, int n2) {
        if (n2 == 1) {
            this.logDSI.log(1000000, 2032070, (long)n);
            try {
                switch (n) {
                    case 1: 
                    case 2: 
                    case 3: 
                    case 4: {
                        DiagnosisApplication diagnosisApplication = this.app.getDiagAppById(1);
                        if (diagnosisApplication != null) {
                            this.logDSI.log(1000000, 2032071, (Object)diagnosisApplication, (long)n);
                            Framework.getHMIService().fireSMEvent(0, 201);
                            diagnosisApplication.performAction(5, n);
                        }
                        else {
                            this.logDSI.log(10000, 2032072, (long)n);
                        }
                    }
                    break;
                    case 5: 
                    case 6: {
                        DiagnosisApplication diagnosisApplication = this.app.getDiagAppById(2);
                        if (diagnosisApplication != null) {
                            this.logDSI.log(1000000, 2032071, (Object)diagnosisApplication, (long)n);
                            Framework.getHMIService().fireSMEvent(0, 202);
                            diagnosisApplication.performAction(5, n);
                        }
                        else {
                            this.logDSI.log(10000, 2032073, (long)n);
                        }
                    }
                    break;
                    default:
                }
            }
            catch (Exception exception) {
                this.logDSI.log(10000, 2032074, (long)n, (Throwable)exception);
            }
        }
    }

    public void updateSwitchUser(int n, int n2) {
        if (n2 == 1) {
            return;
        }
    }

    public void updateTestPictureDisplay(short s, int n) {
        if (n == 1) {
            this.logDSI.log(10000000, 2032075, (long)s);
            s = (short)(s - 1);
            Framework.getHMIService().removePopup(11);
            if (s >= 0 && s < 9) {
                Framework.getSysApp().getModelBank().diagnosisPopupChoice.setValue(s);
                Framework.getHMIService().showPopup(11);
            } else if (s > 17 && s < 28) {
                Framework.getSysApp().getModelBank().diagnosisPopupChoice.setValue(s - 18);
                Framework.getHMIService().showPopup(11);
            }
        }
    }

    public void updateTrafficProgramState(final int n, final int n2) {
        if (n2 == 1) {
            this.logDSI.log(10000000, 2032076, n);
            if (!this.diagnosisSessionActive) {
                this.logDSI.log(100000, 2032077);
                return;
            }
            final DiagnosisApplication diagAppById = this.app.getDiagAppById(1);
            final int n3 = (n == 0) ? 1 : 0;
            if (diagAppById == null) {
                return;
            }
            try {
                diagAppById.performAction(7, n3);
            }
            catch (final Exception ex) {
                this.logDSI.log(10000, 2032074, n, ex);
            }
        }
    }

    public void updateUnitSettings(UnitTypes unitTypes, int n) {
        if (n == 1) {
            this.logDSI.log(10000000, 2032078, (Object)unitTypes);
            DiagnosisApplication diagnosisApplication = this.app.getDiagAppById(9);
            if (diagnosisApplication == null) {
                return;
            }
            try {
                diagnosisApplication.performAction(7, unitTypes);
            }
            catch (Exception exception) {
                this.logDSI.log(10000, 2032074, (Object)unitTypes, (Throwable)exception);
            }
        }
    }

    void setApp(DiagnosisApp diagnosisApp) {
        this.app = diagnosisApp;
    }

    public void updateMenuTimeOut(long l, int n) {
    }

    public void updatePmlPassword(boolean bl, int n) {
        if (n != 1) {
            this.logDSI.log(1000000, "DiagnosisDSIHandler.updatePmlPassword(%1, %2) Update not valid!", bl, (long)n);
            return;
        }
        this.logDSI.log(1000000, "DiagnosisDSIHandler.updatePmlPassword(%1)", bl);
        DiagnosisApplication diagnosisApplication = this.app.getDiagAppById(2);
        try {
            diagnosisApplication.performAction(9, new Boolean(bl));
        }
        catch (Exception exception) {
            this.logDSI.log(10000, "DiagnosisDSIHandler.updatePmlPassword(%1) --> Calling %2 failed!", bl, (Object)diagnosisApplication, (Throwable)exception);
        }
    }

    public void updatePmlLevel(boolean bl, int n) {
        if (n != 1) {
            this.logDSI.log(1000000, "DiagnosisDSIHandler.updatePmlLevel(%1, %2) Update not valid!", bl, (long)n);
            return;
        }
        this.logDSI.log(1000000, "DiagnosisDSIHandler.updatePmlLevel(%1)", bl);
        DiagnosisApplication diagnosisApplication = this.app.getDiagAppById(2);
        try {
            diagnosisApplication.performAction(10, new Boolean(bl));
        }
        catch (Exception exception) {
            this.logDSI.log(10000, "DiagnosisDSIHandler.updatePmlLevel(%1) --> Calling %2 failed!", bl, (Object)diagnosisApplication, (Throwable)exception);
        }
    }

    public void updateEmergencyCallSetting(int n, int n2) {
    }
}

