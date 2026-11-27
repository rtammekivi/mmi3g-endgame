/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.KeyListener;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.log.LogChannel;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.power.PowerEventListener;
import de.audi.atip.sds.SDSService;
import de.audi.atip.sysapp.ClampStateListener;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.fwhmi.EventQueue;
import de.audi.tghu.fwhmi.FwHMI;
import de.audi.tghu.fwhmi.IRootWindowImpl;
import de.audi.tghu.fwkbd.FwKbdDSI;
import java.io.File;
import java.util.Calendar;
import java.util.Date;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.keypanel.DSIKeyPanel;
import org.dsi.ifc.keypanel.DSIKeyPanelListener;
import org.dsi.ifc.keypanel.EncoderInfo;
import org.dsi.ifc.keypanel.KeyInfo;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;
import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.ATIPEventListener;

public class KbdHandlerDSI
implements DSIKeyPanelListener,
PowerEventListener,
ClampStateListener {
    private static final int KEY_COMBO_SET_BACK = 128;
    private static final int KEY_COMBO_SET_CAR = 129;
    private static final int KEY_COMBO_SET_TRAFFIC = 130;
    private static final int KEY_COMBO_CAR_TRAFFIC = 131;
    private static boolean noNavi = SysConst.getSysConst(23) == 0;
    private static int[] mflTypeBitAddressIntArray = new int[]{3, 0, 0, 0, 0, 0, 16, 70};
    private static boolean hasPAMFL = (Framework.getStorageManager().getInt(mflTypeBitAddressIntArray, 0) & 1) != 0;
    private static final int[][] tableDSI = new int[][]{{17, 16}, {15, 1}, {1, 2}, {2, 3}, {3, 4}, {8, 9}, {9, 10}, {10, 13}, {16, 17}, {13, 15}, {11, 11}, {12, 12}, {14, 14}, {4, 5}, {5, 6}, {6, 7}, {7, 8}, {19, 18}, {18, 19}, {23, 43}, {21, 20}, {22, KbdHandlerDSI.getRollerRightKey()}, {128, 24}, {129, 25}, {130, 26}, {131, 27}};
    private static final int[][] tableDSIRC = new int[][]{{17, 16}, {15, 1}, {1, 2}, {2, 3}, {3, 4}, {8, 9}, {9, 10}, {10, 13}, {16, 17}, {13, 15}, {11, 11}, {12, 12}, {14, 14}, {4, 5}, {5, 6}, {6, 36}, {7, 8}};
    private static final int[][] joystickTableDSI = new int[][]{{32, 1}, {25, 2}, {26, 3}, {27, 4}, {28, 5}, {29, 6}, {30, 7}, {31, 8}, {24, 0}};
    private static final int[][] table = tableDSI;
    private BundleContext bundleContext;
    private ServiceTracker dsiKeyPanelTracker;
    private DSIKeyPanel dsiKeyPanel;
    private DSIKeyPanelListener dsiKeyPanelListener;
    private ServiceTracker sdsServiceTracker;
    static SDSService sdsService;
    private ComboKeyDetector comboKeyDetector;
    boolean standBy;
    boolean standBySet;
    boolean kl15On;
    boolean powerstateNoDisplay;
    boolean isB8orQ5;
    LogChannel lcDSIKeyPanel;

    public KbdHandlerDSI(KeyListener keyListener, BundleContext bundleContext) {
        this.bundleContext = bundleContext;
        this.dsiKeyPanelListener = this;
        this.lcDSIKeyPanel = Framework.getLogChannel("Fw.HMIService.DSI.Keypanel");
        this.lcDSIKeyPanel.log(1000000, "KbdHandlerDSI: has MFL-PA = %1, noNavi = %2", hasPAMFL, noNavi);
        this.dsiKeyPanelTracker = new ServiceTracker(bundleContext, (org.dsi.ifc.keypanel.DSIKeyPanel.class).getName(), new ServiceTrackerCustomizer(){

            public Object addingService(ServiceReference serviceReference) {
                Object object = null;
                FwHMI.logHMIServiceHMI.log(10000000, 2032357, object);
                Object object2 = serviceReference.getProperty("DEVICE_NAME");
                FwHMI.logHMIServiceHMI.log(10000000, 2032358, object2);
                Object object3 = serviceReference.getProperty("DEVICE_INSTANCE");
                FwHMI.logHMIServiceHMI.log(10000000, 2032359, object3);
                if (object2 != null) {
                    if (((String)object2).equals((org.dsi.ifc.keypanel.DSIKeyPanel.class).getName())) {
                        object = KbdHandlerDSI.this.bundleContext.getService(serviceReference);
                        KbdHandlerDSI.this.dsiKeyPanel = (DSIKeyPanel)object;
                        try {
                            FwHMI.logHMIServiceHMI.log(10000000, 2032360);
                            KbdHandlerDSI.this.dsiKeyPanel.setNotification(new short[]{1, 2}, (DSIListener)KbdHandlerDSI.this.dsiKeyPanelListener);
                        }
                        catch (DSINonFatalException dSINonFatalException) {
                            FwHMI.logHMIServiceHMI.log(10000000, 2032361);
                            dSINonFatalException.printStackTrace();
                        }
                        catch (DSIFatalException dSIFatalException) {
                            FwHMI.logHMIServiceHMI.log(10000000, 2032362);
                            dSIFatalException.printStackTrace();
                        }
                    }
                } else {
                    FwHMI.logHMIServiceHMI.log(10000000, 2032363);
                }
                return object;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
                FwHMI.logHMIServiceHMI.log(10000000, 2032364, object);
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                FwHMI.logHMIServiceHMI.log(10000000, 2032365, object);
                Object object2 = serviceReference.getProperty("DEVICE_NAME");
                FwHMI.logHMIServiceHMI.log(10000000, 2032366, object2);
                Object object3 = serviceReference.getProperty("DEVICE_INSTANCE");
                FwHMI.logHMIServiceHMI.log(10000000, 2032367, object3);
                if (object2 != null) {
                    if (((String)object2).equals((org.dsi.ifc.keypanel.DSIKeyPanel.class).getName())) {
                        try {
                            ((DSIBase)object).clearNotification((short)1, (DSIListener)KbdHandlerDSI.this.dsiKeyPanelListener);
                            ((DSIBase)object).clearNotification((short)2, (DSIListener)KbdHandlerDSI.this.dsiKeyPanelListener);
                        }
                        catch (DSINonFatalException dSINonFatalException) {
                            FwHMI.logHMIServiceHMI.log(10000000, 2031885);
                            dSINonFatalException.printStackTrace();
                        }
                        catch (DSIFatalException dSIFatalException) {
                            FwHMI.logHMIServiceHMI.log(10000000, 2031886);
                            dSIFatalException.printStackTrace();
                        }
                    }
                } else {
                    FwHMI.logHMIServiceHMI.log(10000000, 2032368);
                }
            }
        });
        this.dsiKeyPanelTracker.open();
        this.sdsServiceTracker = new ServiceTracker(bundleContext, (de.audi.atip.sds.SDSService.class).getName(), new ServiceTrackerCustomizer(){

            public Object addingService(ServiceReference serviceReference) {
                Object var2_2 = null;
                FwHMI.logHMIServiceHMI.log(10000000, 2032357, (Object)var2_2);
                sdsService = (SDSService)KbdHandlerDSI.this.bundleContext.getService(serviceReference);
                return var2_2;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
                FwHMI.logHMIServiceHMI.log(10000000, 2032364, object);
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                FwHMI.logHMIServiceHMI.log(10000000, 2032365, object);
            }
        });
        this.sdsServiceTracker.open();
        this.comboKeyDetector = new ComboKeyDetector(this);
        Framework.getSysApp().registerClampStateListener(this);
        int n = SysConst.getSysConst(30);
        this.isB8orQ5 = n == 3 || n == 4;
    }

    private void abortSDSsession(int n) {
        if (sdsService != null && (n == 1 || n == 2 || n == 3 || n == 4 || n == 5 || n == 6 || n == 7 || n == 8 || n == 13 || n == 14 || n == 15 || n == 9 || n == 11 || n == 10 || n == 12)) {
            FwHMI.logATIPEvent.log(10000000, 2032369);
            sdsService.abortSDSSession();
        }
    }

    public void updateKey(KeyInfo keyInfo) {
        FwHMI.logATIPEvent.log(10000000, 2032370, (Object)keyInfo);
        int n = keyInfo.getKeyEventType();
        switch (n) {
            case 1: {
                if (keyInfo.getKeyEvent() == 34) {
                    Framework.getPowerManager().displayButtonTyped();
                    break;
                }
                if (keyInfo.getKeyboardID() == 4 && (this.standBy || !this.kl15On)) {
                    FwHMI.logHMIServiceHMI.log(1000000, 2032371);
                    break;
                }
                if (keyInfo.getKeyboardID() == 5) {
                    this.fireJoystickEvent(keyInfo.getKeyEvent());
                    break;
                }
                if (this.standBy) {
                    if (keyInfo.getKeyEvent() == 7 || keyInfo.getKeyEvent() == 17) {
                        break;
                    }
                } else if (this.powerstateNoDisplay && (keyInfo.getKeyEvent() == 6 || keyInfo.getKeyEvent() == 7 || keyInfo.getKeyEvent() == 2 || keyInfo.getKeyEvent() == 1 || keyInfo.getKeyEvent() == 4 || keyInfo.getKeyEvent() == 3 || keyInfo.getKeyEvent() == 5 || keyInfo.getKeyEvent() == 15)) {
                    Framework.getPowerManager().displayButtonTyped();
                    if (keyInfo.getKeyEvent() == 7) break;
                }
                if (keyInfo.getKeyboardID() == 1 && this.comboKeyDetector.keyPressedConsumed(keyInfo.getKeyEvent())) break;
                if (keyInfo.getKeyboardID() == 2 || keyInfo.getKeyboardID() == 3) {
                    FwHMI.getHMIServiceImpl().logTimestamp("KbdHandlerDSI.updateKey: RC key pressed");
                    this.fireKeyPressedEvent(keyInfo.getKeyEvent(), tableDSIRC);
                    break;
                }
                FwHMI.getHMIServiceImpl().logTimestamp("KbdHandlerDSI.updateKey: KeyPressed");
                this.fireKeyPressedEvent(keyInfo.getKeyEvent(), table);
                break;
            }
            case 0: {
                if (keyInfo.getKeyboardID() == 4 && (this.standBy || !this.kl15On)) {
                    FwHMI.logHMIServiceHMI.log(1000000, 2032371);
                    break;
                }
                if (keyInfo.getKeyboardID() == 5) {
                    this.fireJoystickEvent(keyInfo.getKeyEvent());
                    break;
                }
                if (this.comboKeyDetector.keyReleasedConsumed(keyInfo.getKeyEvent())) break;
                if (keyInfo.getKeyboardID() == 2 || keyInfo.getKeyboardID() == 3) {
                    this.fireKeyReleasedEvent(keyInfo.getKeyEvent(), tableDSIRC);
                    break;
                }
                this.fireKeyReleasedEvent(keyInfo.getKeyEvent(), table);
                break;
            }
            case 3: {
                if (this.standBy && keyInfo.getKeyboardID() == 4) {
                    FwHMI.logHMIServiceHMI.log(1000000, 2032372);
                    break;
                }
                this.fireKeyLongPressedEvent(keyInfo.getKeyEvent());
                break;
            }
            case 2: {
                if (this.standBy && keyInfo.getKeyboardID() == 4) {
                    FwHMI.logHMIServiceHMI.log(1000000, 2032372);
                    break;
                }
                if (keyInfo.getKeyEvent() == 19) {
                    this.fireKeyDoublePressedEvent(keyInfo.getKeyEvent());
                    break;
                }
                FwHMI.getHMIServiceImpl().logTimestamp("KbdHandlerDSI.updateKey: KeyDoublePressed --> KeyPressed");
                FwHMI.logATIPEvent.log(10000000, 2032373);
                this.fireKeyPressedEvent(keyInfo.getKeyEvent(), table);
                break;
            }
            default: {
                FwHMI.logHMIServiceHMI.log(10000, 2032374, (long)n);
            }
        }
        FwHMI.logHMIServiceHMI.log(10000000, 2032375);
    }

    public void updateEncoder(EncoderInfo encoderInfo) {
        FwHMI.logATIPEvent.log(10000000, 2032376, (Object)encoderInfo);
        int n = encoderInfo.getKeyIndex();
        switch (n) {
            case 16: {
                int n2 = 17;
                if (encoderInfo.getIncCounter() > 0) {
                    this.fireWheelButtonEvent(n2, 0, encoderInfo.getIncCounter());
                    break;
                }
                this.fireWheelButtonEvent(n2, 1, -1 * encoderInfo.getIncCounter());
                break;
            }
            case 17: {
                FwHMI.logBenchmark.log(1000000, 2032377, (Object)encoderInfo);
                if (encoderInfo.getIncCounter() > 0) {
                    this.fireWheelButtonEvent(16, 0, encoderInfo.getIncCounter());
                    break;
                }
                this.fireWheelButtonEvent(16, 1, -1 * encoderInfo.getIncCounter());
                break;
            }
            case 22: {
                if (!this.kl15On) {
                    FwHMI.logHMIServiceHMI.log(1000000, 2032378);
                    break;
                }
                if (encoderInfo.getIncCounter() > 0) {
                    this.fireWheelButtonEvent(16, 0, encoderInfo.getIncCounter());
                    break;
                }
                this.fireWheelButtonEvent(16, 1, -1 * encoderInfo.getIncCounter());
                break;
            }
            case 21: {
                if (!this.kl15On) {
                    FwHMI.logHMIServiceHMI.log(1000000, 2032379);
                    break;
                }
                if (encoderInfo.getIncCounter() > 0) {
                    this.fireWheelButtonEvent(20, 0, encoderInfo.getIncCounter());
                    break;
                }
                this.fireWheelButtonEvent(20, 1, -1 * encoderInfo.getIncCounter());
                break;
            }
            default: {
                FwHMI.logHMIServiceHMI.log(10000, 2032380, (long)n);
            }
        }
        FwHMI.logHMIServiceHMI.log(10000000, 2032381);
    }

    public void updateErrorCode(int n) {
        FwHMI.logHMIServiceHMI.log(10000, 2032382, (long)n);
    }

    public void handleError(int n, int n2, String string) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032383, (long)n, (long)n2);
        FwHMI.logHMIServiceHMI.log(10000000, 2032384, (Object)string);
    }

    void fireKeyPressedEvent(int n, int[][] nArray) {
        int n3 = 0;
        int n2;
        for (n2 = 0; n2 < nArray.length; ++n2) {
            if (nArray[n2][0] == n) {
                n3 = nArray[n2][1];
                break;
            }
        }
        FwHMI.logHMIServiceHMI.log(10000000, 2032385, (long)n, (long)n3);
        if (n2 == nArray.length) {
            n3 = n;
            FwHMI.logHMIServiceHMI.log(10000, "KbdHandler.fireKeyPressedEvent(): unknown inputKeyCode -> ignored!");
            return;
        }
        this.abortSDSsession(n3);
        EventQueue.getEventSink().postEvent(new KeyEvent(IRootWindowImpl.getInstance(), 10401, System.currentTimeMillis(), n3));
        FwHMI.logATIPEvent.log(10000000, 2032387);
    }

    void fireKeyLongPressedEvent(int n) {
        if (n == 19) {
            EventQueue.getEventSink().postEvent(new KeyEvent(IRootWindowImpl.getInstance(), 10401, System.currentTimeMillis(), 23));
            FwHMI.logATIPEvent.log(10000000, 2032388);
        } else {
            FwHMI.logATIPEvent.log(100000, 2032389, (long)n);
        }
    }

    void fireKeyDoublePressedEvent(int n) {
        if (n == 19) {
            EventQueue.getEventSink().postEvent(new KeyEvent(IRootWindowImpl.getInstance(), 10401, System.currentTimeMillis(), 28));
            FwHMI.logATIPEvent.log(10000000, 2032390);
        } else {
            FwHMI.logATIPEvent.log(100000, 2032391, (long)n);
        }
    }

    void fireKeyReleasedEvent(int n, int[][] nArray) {
        int n3 = 0;
        int n2;
        for (n2 = 0; n2 < nArray.length; ++n2) {
            if (nArray[n2][0] == n) {
                n3 = nArray[n2][1];
                break;
            }
        }
        FwHMI.logHMIServiceHMI.log(10000000, 2032392, (long)n, (long)n3);
        if (n2 == nArray.length) {
            n3 = n;
            FwHMI.logHMIServiceHMI.log(10000, "KbdHandler.fireKeyReleasedEvent(): unknown inputKeyCode -> ignored!");
            return;
        }
        EventQueue.getEventSink().postEvent(new KeyEvent(IRootWindowImpl.getInstance(), 10402, System.currentTimeMillis(), n3));
        FwHMI.logATIPEvent.log(10000000, 2032394);
    }

    void fireWheelButtonEvent(int n, int n2, int n3) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032395, (long)n, (long)n2, (long)n3);
        EventQueue.getEventSink().postEvent(new WheelButtonEvent(IRootWindowImpl.getInstance(), 10403, 0L, n, n2, n3));
        FwHMI.logATIPEvent.log(10000000, 2032396);
    }

    void fireJoystickEvent(int n) {
        int n3 = 0;
        int n2;
        for (n2 = 0; n2 < joystickTableDSI.length; ++n2) {
            if (joystickTableDSI[n2][0] == n) {
                n3 = joystickTableDSI[n2][1];
                break;
            }
        }
        FwHMI.logHMIServiceHMI.log(10000000, 2032397, (long)n, (long)n3);
        if (n2 == table.length) {
            n3 = n;
            FwHMI.logHMIServiceHMI.log(10000000, 2032398);
        }
        EventQueue.getEventSink().postEvent(new JoystickEvent(IRootWindowImpl.getInstance(), 10404, System.currentTimeMillis(), 22, n3));
        FwHMI.logATIPEvent.log(10000000, 2032399);
    }

    public void close() {
    }

    public static String keyCodeToAudiText(int n) {
        switch (n) {
            case 16: {
                return "INC_FCC_VOL";
            }
            case 1: {
                return "KBD_FCC_TUN";
            }
            case 2: {
                return "KBD_FCC_MED";
            }
            case 3: {
                return "KBD_FCC_MAIL";
            }
            case 4: {
                return "KBD_FCC_TEL";
            }
            case 9: {
                return "KBD_FCC_SK_NW";
            }
            case 10: {
                return "KBD_FCC_SK_SW";
            }
            case 13: {
                return "KBD_FCC_PREV";
            }
            case 17: {
                return "INC_FCC_MENU";
            }
            case 15: {
                return "KBD_FCC_BACK";
            }
            case 11: {
                return "KBD_FCC_SK_NE";
            }
            case 12: {
                return "KBD_FCC_SK_SE";
            }
            case 14: {
                return "KBD_FCC_NEXT";
            }
            case 5: {
                return "KBD_FCC_NAVI";
            }
            case 6: {
                return "KBD_FCC_TRF";
            }
            case 7: {
                return "KBD_FCC_CAR";
            }
            case 8: {
                return "KBD_FCC_SET";
            }
            case 18: {
                return "KBD_MFL_PTT";
            }
            case 19: {
                return "KBD_MFL_MODE";
            }
            case 20: {
                return "INC_MFL_ROLLER_LEFT";
            }
            case 21: {
                return "INC_MFL_ROLLER_RIGHT";
            }
        }
        return "UNKNOWN";
    }

    public void asyncException(int n, String string, int n2) {
        FwHMI.logHMIServiceHMI.log(10000, 2032400, (long)n, (long)n2);
    }

    public void updateKey(KeyInfo keyInfo, int n) {
        if (n != 1) {
            return;
        }
        this.updateKey(keyInfo);
    }

    public void processPowerEvent(int n) {
        this.powerstateNoDisplay = false;
        switch (n) {
            case 3: {
                FwHMI.logHMIServiceMain.log(10000000, 2032401);
                if (!this.standBy) {
                    this.standBy = true;
                    this.standBySet = true;
                }
                break;
            }
            case 1: {
                FwHMI.logHMIServiceMain.log(10000000, 2032402);
                this.standBy = false;
                break;
            }
            case 5: {
                FwHMI.logHMIServiceMain.log(10000000, 2032403);
                if (!this.standBy) {
                    this.standBy = true;
                    this.standBySet = true;
                }
                break;
            }
            case 2: {
                FwHMI.logHMIServiceMain.log(10000000, 2032404);
                this.powerstateNoDisplay = true;
                break;
            }
            default: {
                FwHMI.logHMIServiceMain.log(10000000, 2032405);
            }
        }
    }

    public void updateEncoder(EncoderInfo encoderInfo, int n) {
        if (n != 1) {
            return;
        }
        this.updateEncoder(encoderInfo);
    }

    public void updateClampSState(boolean bl) {
    }

    public void updateClamp15State(boolean bl) {
        FwHMI.logHMIServiceHMI.log(1000000, 2032406, bl);
        this.kl15On = bl;
    }

    public void updateClampXState(boolean bl) {
    }

    private static int getRollerRightKey() {
        if (hasPAMFL || noNavi) {
            return 16;
        }
        return 43;
    }

    private static class ComboKeyDetector
    implements TimerListener {
        private static final int STATE_INIT = 0;
        private static final int STATE_BEGIN_COMBO = 1;
        private static final int STATE_COMBO = 2;
        private static final int T_KEY_DELAY = 500;
        private static final int T_KEY_COMBO = 2500;
        private static int comboState = 0;
        private int key1;
        private int key2;
        private Timer keydelayTimer = new Timer("keydelay", 5, null, this, 500L, true);
        private Timer keycomboTimer = new Timer("keycombo", 5, null, this, 2500L, true);
        private KbdHandlerDSI kbdHandlerDSI;
        static int screenNr;
        private Calendar currCalendar = Calendar.getInstance();
        private Calendar sysCalendar = Calendar.getInstance();
        private String defaultDir0 = "/fs/sd0";
        private String defaultDir1 = "/fs/sd1";
        private String defaultDir2 = "/mnt/sdcard10t6";
        private String defaultDir3 = "/mnt/sdcard20t6";
        private String defaultDir4 = "/mnt/sdcard10t11";
        private String defaultDir5 = "/mnt/sdcard20t11";
        private String defaultDir6 = "/fs/usb0";
        private String defaultDir7 = "/fs/usb1";

        public ComboKeyDetector(KbdHandlerDSI kbdHandlerDSI) {
            this.kbdHandlerDSI = kbdHandlerDSI;
        }

        synchronized boolean keyPressedConsumed(int n) {
            switch (comboState) {
                case 0: {
                    if (this.isKey1(n)) {
                        comboState = 1;
                        this.key1 = n;
                        this.keydelayTimer.restart();
                        return true;
                    }
                    break;
                }
                case 1: {
                    if (this.isKey2(n)) {
                        comboState = 2;
                        this.key2 = n;
                        this.keydelayTimer.cancel();
                        this.keycomboTimer.restart();
                        return true;
                    }
                    break;
                }
                case 2: {
                    comboState = 0;
                    this.kbdHandlerDSI.fireKeyPressedEvent(this.key1, table);
                    this.kbdHandlerDSI.fireKeyPressedEvent(this.key2, table);
                    this.keycomboTimer.cancel();
                    return true;
                }
            }
            return false;
        }

        synchronized boolean keyReleasedConsumed(int n) {
            switch (comboState) {
                case 0: {
                    break;
                }
                case 1: {
                    this.kbdHandlerDSI.fireKeyPressedEvent(this.key1, table);
                    comboState = 0;
                    break;
                }
                case 2: {
                    this.kbdHandlerDSI.fireKeyPressedEvent(this.key1, table);
                    this.kbdHandlerDSI.fireKeyPressedEvent(this.key2, table);
                    comboState = 0;
                    break;
                }
                default:
            }
            return false;
        }

        public synchronized void fireTimer(Timer timer) {
            if (timer == this.keydelayTimer) {
                if (comboState == 1) {
                    this.kbdHandlerDSI.fireKeyPressedEvent(this.key1, table);
                    comboState = 0;
                }
            } else if (timer == this.keycomboTimer && comboState == 2) {
                this.fireCombiKeyPressedEvent();
                comboState = 0;
            }
        }

        public void cancelTimer(Timer timer) {
        }

        private boolean isKey1(int n) {
            if (n == 7 || n == 10 || n == 9) {
                return true;
            }
            return false;
        }

        private boolean isKey2(int n) {
            return this.key1 == 7 && n == 13 || this.key1 == 7 && n == 6 || this.key1 == 10 && n == 14 || this.key1 == 7 && n == 5 || this.key1 == 9 && n == 12 || this.key1 == 9 && n == 11;
        }

        private void fireCombiKeyPressedEvent() {
            if (this.key1 == 7 && this.key2 == 13) {
                this.kbdHandlerDSI.fireKeyPressedEvent(128, table);
            } else if (this.key1 == 7 && this.key2 == 6) {
                this.kbdHandlerDSI.fireKeyPressedEvent(129, table);
            } else if (this.key1 == 10 && this.key2 == 14) {
                this.kbdHandlerDSI.fireKeyPressedEvent(130, table);
                String string = this.getScreenshotName();
                if (string != null) {
                    FwHMI.getHMIServiceImpl().takeScreenshot(0, string);
                    FwKbdDSI.getInstance().blink();
                }
            } else if (this.key1 == 7 && this.key2 == 5) {
                this.kbdHandlerDSI.fireKeyPressedEvent(131, table);
            } else if (this.key1 == 9 && this.key2 == 12) {
                Framework.getMessageDistributor().sendMessage(41);
                FwKbdDSI.getInstance().blink();
            } else if (this.key1 == 9 && this.key2 == 11) {
                Framework.getMessageDistributor().sendMessage(46);
            }
        }

        private String getScreenshotName() {
            final StringBuffer sb = new StringBuffer(40);
            String s;
            if (new File(this.defaultDir0).exists()) {
                s = this.defaultDir0;
                this.reMountFs(this.defaultDir0);
            }
            else if (new File(this.defaultDir1).exists()) {
                s = this.defaultDir1;
                this.reMountFs(this.defaultDir1);
            }
            else if (new File(this.defaultDir2).exists()) {
                s = this.defaultDir2;
                this.reMountFs(this.defaultDir2);
            }
            else if (new File(this.defaultDir3).exists()) {
                s = this.defaultDir3;
                this.reMountFs(this.defaultDir3);
            }
            else if (new File(this.defaultDir4).exists()) {
                s = this.defaultDir4;
                this.reMountFs(this.defaultDir4);
            }
            else if (new File(this.defaultDir5).exists()) {
                s = this.defaultDir5;
                this.reMountFs(this.defaultDir5);
            }
            else if (new File(this.defaultDir6).exists()) {
                s = this.defaultDir6;
                this.reMountFs(this.defaultDir6);
            }
            else if (new File(this.defaultDir7).exists()) {
                s = this.defaultDir7;
                this.reMountFs(this.defaultDir7);
            }
            else {
                s = null;
            }
            if (s != null) {
                this.currCalendar.setTime(((DateMetric)Framework.getSysApp().getClock().getMetric()).getDate());
                this.sysCalendar.setTime(new Date(System.currentTimeMillis()));
                sb.append(s);
                sb.append("/Screen_");
                sb.append(ComboKeyDetector.screenNr++);
                sb.append('_');
                this.appendDate(sb, this.currCalendar);
                sb.append('_');
                this.appendTime(sb, this.currCalendar);
                sb.append('_');
                this.appendTime(sb, this.sysCalendar);
                sb.append(".png");
                FwHMI.logHMIServiceHMI.log(10000000, 2032407, sb.toString());
                return sb.toString();
            }
            FwHMI.logHMIServiceHMI.log(10000, 2032408);
            return null;
        }

        private void appendDate(StringBuffer stringBuffer, Calendar calendar) {
            int n = calendar.get(5);
            int n2 = calendar.get(2) + 1;
            int n3 = calendar.get(1) - 2000;
            if (n3 < 10) {
                stringBuffer.append(0);
            }
            stringBuffer.append(n3);
            if (n2 < 10) {
                stringBuffer.append(0);
            }
            stringBuffer.append(n2);
            if (n < 10) {
                stringBuffer.append(0);
            }
            stringBuffer.append(n);
        }

        private void appendTime(StringBuffer stringBuffer, Calendar calendar) {
            int n = calendar.get(11);
            int n2 = calendar.get(12);
            if (n < 10) {
                stringBuffer.append(0);
            }
            stringBuffer.append(n);
            if (n2 < 10) {
                stringBuffer.append(0);
            }
            stringBuffer.append(n2);
        }

        private void reMountFs(String string) {
            FwHMI.logHMIServiceHMI.log(10000, 2032409, (Object)string);
            try {
                int n = Runtime.getRuntime().exec(new String[]{"mount", "-u", string}).waitFor();
                if (n != 0) {
                    FwHMI.logHMIServiceHMI.log(10000, 2032410, (long)n);
                }
            }
            catch (Exception exception) {
                FwHMI.logHMIServiceHMI.log(10000, 2032411, (Throwable)exception);
            }
        }
    }
}

