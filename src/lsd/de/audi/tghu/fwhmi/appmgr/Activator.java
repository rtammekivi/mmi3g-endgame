/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi.appmgr;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ButtonModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.i18n.I18NTarget;
import de.audi.atip.log.LogChannel;
import java.util.Dictionary;
import java.util.Hashtable;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceRegistration;

public class Activator
extends AbstractActivator
implements HMIApplication,
I18NTarget {
    private ServiceRegistration serviceRegistration;
    protected LogChannel logSettingsHMI;
    protected LogChannel logSettingsMain;
    protected LogChannel logdefault;
    private HMIService hmiService = null;
    private static final int SM_EVENT_TUN = 101;
    private static final int SM_EVENT_MED = 102;
    private static final int SM_EVENT_NET = 107;
    private static final int SM_EVENT_TEL = 103;
    private static final int SM_EVENT_NAV = 104;
    private static final int SM_EVENT_INFO = 105;
    private static final int SM_EVENT_CAR = 106;
    private static final int SM_EVENT_SETUP = 111;
    private static final int SM_EVENT_SET_BACK = 151;
    private static final int SM_EVENT_SET_CAR = 152;
    private static final int SM_EVENT_SET_TRAFFIC = 153;
    private static final int SM_EVENT_CAR_TRAFFIC = 154;
    private static final int SM_EVENT_MODE = 150;
    private ButtonModel[] hardkeys;
    private ButtonListener buttonListener = new ButtonListener(){

        public void keyPressed(int n) {
            Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.ButtonListener.keyPressed(%1)", (long)n);
        }

        public void keyTyped(int i) {
            Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.ButtonListener.keyTyped(%1)", i);
            switch (i) {
                case 1:
                    Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.keyTyped(): sending SMEvent SM_EVENT_TUN");
                    if (Activator.this.hmiService != null) {
                        Activator.this.hmiService.fireSMEvent(0, 101);
                        Activator.this.hmiService.fireSMEvent(1, 101);
                    }
                    break;
                case 2:
                    Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.keyTyped(): sending SMEvent SM_EVENT_MED");
                    if (Activator.this.hmiService != null) {
                        Activator.this.hmiService.fireSMEvent(0, 102);
                        Activator.this.hmiService.fireSMEvent(1, 102);
                    }
                    break;
                case 3:
                    Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.keyTyped(): sending SMEvent SM_EVENT_NET");
                    if (Activator.this.hmiService != null) {
                        Activator.this.hmiService.fireSMEvent(0, 107);
                        Activator.this.hmiService.fireSMEvent(1, 107);
                    }
                    break;
                case 4:
                    Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.keyTyped(): sending SMEvent SM_EVENT_TEL");
                    if (Activator.this.hmiService != null) {
                        Activator.this.hmiService.fireSMEvent(0, 103);
                        Activator.this.hmiService.fireSMEvent(1, 103);
                    }
                    break;
                case 5:
                    Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.keyTyped(): sending SMEvent SM_EVENT_NAV");
                    if (Activator.this.hmiService != null) {
                        Activator.this.hmiService.fireSMEvent(0, 104);
                        Activator.this.hmiService.fireSMEvent(1, 104);
                    }
                    break;
                case 6:
                    Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.keyTyped(): sending SMEvent SM_EVENT_INFO");
                    if (Activator.this.hmiService != null) {
                        Activator.this.hmiService.fireSMEvent(0, 105);
                        Activator.this.hmiService.fireSMEvent(1, 105);
                    }
                    break;
                case 7:
                    Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.keyTyped(): sending SMEvent SM_EVENT_CAR");
                    if (Activator.this.hmiService != null) {
                        Activator.this.hmiService.fireSMEvent(0, 106);
                    }
                    break;
                case 8:
                    Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.keyTyped(): sending SMEvent SM_EVENT_SETUP");
                    if (Activator.this.hmiService != null) {
                        Activator.this.hmiService.fireSMEvent(0, 111);
                    }
                    break;
                case 9:
                    Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.keyTyped(): sending SMEvent SM_EVENT_MODE");
                    if (Activator.this.hmiService != null) {
                        Activator.this.hmiService.fireSMEvent(0, 150);
                        Activator.this.hmiService.fireSMEvent(1, 150);
                    }
                    break;
                case 10:
                    Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.keyTyped(): sending SMEvent SM_EVENT_SET_BACK");
                    if (Activator.this.hmiService != null) {
                        Activator.this.hmiService.fireSMEvent(0, 151);
                        Activator.this.hmiService.fireSMEvent(1, 151);
                    }
                    break;
                case 11:
                    Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.keyTyped(): sending SMEvent SM_EVENT_SET_CAR");
                    if (Activator.this.hmiService != null) {
                        Activator.this.hmiService.fireSMEvent(0, 152);
                        Activator.this.hmiService.fireSMEvent(1, 152);
                    }
                    break;
                case 12:
                    Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.keyTyped(): sending SMEvent SM_EVENT_SET_TRAFFIC");
                    if (Activator.this.hmiService != null) {
                        Activator.this.hmiService.fireSMEvent(0, 153);
                        Activator.this.hmiService.fireSMEvent(1, 153);
                    }
                    break;
                case 13:
                    Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.keyTyped(): sending SMEvent SM_EVENT_CAR_TRAFFIC");
                    if (Activator.this.hmiService != null) {
                        Activator.this.hmiService.fireSMEvent(0, 154);
                        Activator.this.hmiService.fireSMEvent(1, 154);
                    }
                    break;
            }
        }

        public void keyReleased(int n) {
            Activator.this.logSettingsHMI.log(10000000, "ApplicationManager.ButtonListener.keyReleased(%1)", (long)n);
        }
    };

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.logTimestamp("Before Activator.");
        if (this.logChannelFactory != null) {
            this.logSettingsHMI = this.logChannelFactory.getLogChannel("Fw.AppMgr.HMI");
            this.logSettingsMain = this.logChannelFactory.getLogChannel("Fw.AppMgr.Main");
            this.logdefault = this.logChannelFactory.getLogChannel("Fw.default");
        }
        this.logSettingsMain.log(10000000, "ApplicationManager - start() - 1 ...");
        this.logSettingsMain.log(1000000, "ApplicationManager - start InfotainmentRecoder ...");
        Framework.getJDSIAdmin().startDSIService("org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorder", 0);
        this.hmiService = Framework.getHMIService();
        this.hardkeys = new ButtonModel[13];
        this.hardkeys[0] = new ButtonModel(1);
        this.hardkeys[1] = new ButtonModel(2);
        this.hardkeys[2] = new ButtonModel(3);
        this.hardkeys[3] = new ButtonModel(4);
        this.hardkeys[4] = new ButtonModel(5);
        this.hardkeys[5] = new ButtonModel(6);
        this.hardkeys[6] = new ButtonModel(7);
        this.hardkeys[7] = new ButtonModel(8);
        this.hardkeys[8] = new ButtonModel(9);
        this.hardkeys[9] = new ButtonModel(10);
        this.hardkeys[10] = new ButtonModel(11);
        this.hardkeys[11] = new ButtonModel(12);
        this.hardkeys[12] = new ButtonModel(13);
        for (int i = 0; i < this.hardkeys.length; ++i) {
            this.hardkeys[i].setButtonListener(this.buttonListener);
        }
        Hashtable hashtable = new Hashtable();
        hashtable.put("ApplicationName", "ApplicationManager");
        hashtable.put("ModuleID", new Integer(0));
        this.serviceRegistration = bundleContext.registerService((de.audi.atip.hmi.HMIApplication.class).getName(), (Object)this, (Dictionary)hashtable);
        this.logSettingsMain.log(10000000, "ApplicationManager - start() - finished");
        this.logTimestamp("After Activator.");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (this.serviceRegistration != null) {
            this.serviceRegistration.unregister();
            this.serviceRegistration = null;
        }
        this.hmiService = null;
        this.logChannelFactory.deleteChannel("FwAppMgr.HMI");
        this.logChannelFactory.deleteChannel("FwAppMgr.Main");
        super.stop(bundleContext);
    }

    public HMIModel[] getModels() {
        return this.hardkeys;
    }

    public HMIModel getModel(int n) {
        switch (n) {
            case 1: {
                return this.hardkeys[0];
            }
            case 2: {
                return this.hardkeys[1];
            }
            case 3: {
                return this.hardkeys[2];
            }
            case 4: {
                return this.hardkeys[3];
            }
            case 5: {
                return this.hardkeys[4];
            }
            case 6: {
                return this.hardkeys[5];
            }
            case 7: {
                return this.hardkeys[6];
            }
            case 8: {
                return this.hardkeys[7];
            }
            case 9: {
                return this.hardkeys[8];
            }
            case 10: {
                return this.hardkeys[9];
            }
            case 11: {
                return this.hardkeys[10];
            }
            case 12: {
                return this.hardkeys[11];
            }
            case 13: {
                return this.hardkeys[12];
            }
        }
        return null;
    }

    public int getId() {
        return 0;
    }

    public ButtonModelGUI getVirtualButton(int n) {
        return null;
    }

    public ButtonModelGUI[] getVirtualButtons() {
        return this.hardkeys;
    }

    public void popupVisible(int n) {
    }

    public void popupHidden(int n) {
    }

    public void popupRemoved(int n) {
    }

    public void screenVisible(int n) {
    }

    public void screenHidden(int n) {
    }

    public void setLanguage(int n) {
    }

}

