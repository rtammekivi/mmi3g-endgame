/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.SwdlProgressDSIHandler;
import de.audi.tghu.swdl.app.Utilities;
import java.util.ArrayList;
import java.util.Iterator;
import java.util.StringTokenizer;

public class PopupHandler
implements ButtonListener,
ChoiceListener {
    static boolean[] hmiPopupSingle = new boolean[]{true, true, false, false, false, true, true, true, true, true, true, true};
    static int[] removeOnAbort = new int[]{3, 4, 5, 7};
    static final int OFFSET_ABORT_DEVICE = 0;
    static final int OFFSET_ABORT_COMPLETLY = 1;
    static final int OFFSET_RETRY = 2;
    static final int OFFSET_CANCEL = 3;
    static final int OFFSET_CONTINUE = 4;
    static final int OFFSET_OK = 5;
    static int[][] hmiPopupButtons = new int[][]{{0, 0, 0, 1, 0, 0}, {1, 1, 0, 0, 1, 0}, {0, 1, 1, 1, 0, 0}, {0, 1, 1, 1, 0, 0}, {0, 1, 1, 1, 0, 0}, {0, 1, 1, 0, 1, 0}, {0, 0, 0, 0, 0, 1}, {0, 1, 1, 0, 0, 0}, {0, 0, 0, 1, 0, 0}, {0, 1, 0, 0, 0, 0}, {0, 0, 1, 1, 0, 0}, {0, 1, 0, 0, 0, 0}};
    static int[] hmiSelectDefaultButton = new int[]{0, 2, 1, 1, 1, 1, 5, 1, 0, 4, 1, 4};
    static int[] hmiPopupDefaultReply = new int[]{4, 5, 3, 3, 3, 3, 6, 3, 4, 2, 3, 2};
    ArrayList popupStack;
    int expectHide = 0;
    SwdlProgressDSIHandler progressDSIHandler;
    boolean allowPopups = true;
    int metainfoRetries = 0;

    public PopupHandler(SwdlProgressDSIHandler swdlProgressDSIHandler) {
        this.progressDSIHandler = swdlProgressDSIHandler;
        this.popupStack = new ArrayList();
        this.getPopupSkipDeviceButton().setButtonListener(this);
        this.getPopupInterruptButton().setButtonListener(this);
        this.getPopupRetryButton().setButtonListener(this);
        this.getPopupCancelButton().setButtonListener(this);
        this.getPopupContinueButton().setButtonListener(this);
        this.getPopupOkButton().setButtonListener(this);
        this.getPopupActionChoice().setChoiceListener(this);
        this.enablePopups();
    }

    void enablePopups() {
        SwdlApp.logHMI.log(1000000, 0x11010D);
        this.allowPopups = true;
    }

    void disablePopups() {
        SwdlApp.logHMI.log(1000000, 0x11010E);
        this.allowPopups = false;
    }

    synchronized SwdlPopup lookup(int n, String string) {
        Iterator iterator = this.popupStack.iterator();
        while (iterator.hasNext()) {
            SwdlPopup swdlPopup = (SwdlPopup)iterator.next();
            if (swdlPopup.popUpType == n && swdlPopup.id.equals(string)) {
                return swdlPopup;
            }
        }
        return null;
    }

    synchronized SwdlPopup lookup(int n) {
        Iterator iterator = this.popupStack.iterator();
        while (iterator.hasNext()) {
            SwdlPopup swdlPopup = (SwdlPopup)iterator.next();
            if (swdlPopup.popUpType == n) {
                return swdlPopup;
            }
        }
        return null;
    }

    synchronized SwdlPopup top() {
        if (this.popupStack.size() > 0) {
            return (SwdlPopup)this.popupStack.get(0);
        }
        return null;
    }

    void insert(SwdlPopup swdlPopup) {
        int n;
        for (n = 0; n < this.popupStack.size() && ((SwdlPopup)this.popupStack.get((int)n)).prio >= swdlPopup.prio; ++n) {
        }
        this.popupStack.add(n, swdlPopup);
    }

    void remove(SwdlPopup swdlPopup) {
        if (swdlPopup != null) {
            this.popupStack.remove(swdlPopup);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void completeAbort() {
        synchronized (de.audi.tghu.swdl.app.PopupHandler.SwdlPopup.class) {
            SwdlPopup swdlPopup = this.top();
            for (int i = 0; i < removeOnAbort.length; ++i) {
                int n = removeOnAbort[i];
                SwdlPopup swdlPopup2 = this.lookup(n);
                while (swdlPopup2 != null) {
                    this.remove(swdlPopup2);
                    swdlPopup2 = this.lookup(n);
                }
            }
            this.updatePopUp(swdlPopup);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void removeAllPopups() {
        synchronized (de.audi.tghu.swdl.app.PopupHandler.SwdlPopup.class) {
            SwdlPopup swdlPopup = this.top();
            this.popupStack.clear();
            this.updatePopUp(swdlPopup);
        }
    }

    void updatePopUp(SwdlPopup swdlPopup) {
        SwdlApp.logHMI.log(10000000, 0x11010F, (long)this.popupStack.size());
        if (swdlPopup != this.top()) {
            SwdlApp.logHMI.log(10000000, 0x110110);
            if (swdlPopup != null) {
                swdlPopup.hide();
                ++this.expectHide;
                SwdlApp.logHMI.log(10000000, 0x110111, (long)this.expectHide);
            }
            if (this.top() != null) {
                this.top().show();
            }
            SwdlApp.logHMI.log(10000000, 0x110112);
        }
    }

    static String getI18nText(int n) {
        return Framework.getHMIService().getText(n);
    }

    static String getPopupTemplateText(int n) {
        switch (n) {
            case 0: {
                return PopupHandler.getI18nText(177193);
            }
            case 1: {
                return PopupHandler.getI18nText(177199);
            }
            case 2: {
                return PopupHandler.getI18nText(177200);
            }
            case 3: {
                return PopupHandler.getI18nText(177201);
            }
            case 4: {
                return PopupHandler.getI18nText(177202);
            }
            case 5: {
                return PopupHandler.getI18nText(177203);
            }
            case 6: {
                return PopupHandler.getI18nText(177205);
            }
            case 7: {
                return PopupHandler.getI18nText(177206);
            }
            case 8: {
                return PopupHandler.getI18nText(177194);
            }
            case 9: {
                return PopupHandler.getI18nText(177195);
            }
            case 10: {
                return PopupHandler.getI18nText(177196);
            }
            case 11: {
                return PopupHandler.getI18nText(177197);
            }
        }
        return null;
    }

    ChoiceModelApp getPopupActionChoice() {
        return SwdlApp.modelPool.swdlPopupActionChoice;
    }

    ButtonModelApp getPopupSkipDeviceButton() {
        return SwdlApp.modelPool.swdlPopupSkipButton;
    }

    ButtonModelApp getPopupInterruptButton() {
        return SwdlApp.modelPool.swdlPopupInterruptButton;
    }

    ButtonModelApp getPopupRetryButton() {
        return SwdlApp.modelPool.swdlPopupRetryButton;
    }

    ButtonModelApp getPopupCancelButton() {
        return SwdlApp.modelPool.swdlPopupCancelButton;
    }

    ButtonModelApp getPopupContinueButton() {
        return SwdlApp.modelPool.swdlPopupContinueButton;
    }

    ButtonModelApp getPopupOkButton() {
        return SwdlApp.modelPool.swdlPopupOkButton;
    }

    ChoiceModelApp getPopupSkipDeviceChoice() {
        return SwdlApp.modelPool.swdlPopupSkipVIsibleChoice;
    }

    ChoiceModelApp getPopupInterruptChoice() {
        return SwdlApp.modelPool.swdlPopupInterruptVisibleChoice;
    }

    ChoiceModelApp getPopupRetryChoice() {
        return SwdlApp.modelPool.swdlPopupRetryVisibleChoice;
    }

    ChoiceModelApp getPopupCancelChoice() {
        return SwdlApp.modelPool.swdlPopupCancelVisibleChoice;
    }

    ChoiceModelApp getPopupContinueChoice() {
        return SwdlApp.modelPool.swdlPopupContinueVisibleChoice;
    }

    ChoiceModelApp getPopupOkChoice() {
        return SwdlApp.modelPool.swdlPopupOkVisibleChoice;
    }

    LabelModelApp getPopupSubtitle() {
        return SwdlApp.modelPool.swdlPopupSubTitleLabel;
    }

    LabelModelApp getPopupTextLabel() {
        return SwdlApp.modelPool.swdlPopupTextLabel;
    }

    private LabelModelApp getInterruptCountdownLabel() {
        return SwdlApp.modelPool.swdlInterruptCountdownLabel;
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        SwdlApp.logHMI.log(1000000, 1114292, (long)n);
        SwdlPopup swdlPopup = this.top();
        if (swdlPopup != null) {
            switch (n) {
                default: 
            }
            SwdlApp.logHMI.log(10000000, 0x110114, (long)n);
            return;
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        SwdlApp.logHMI.log(1000000, "Item Selected: %1 %2", (long)n, (long)n2);
        SwdlPopup swdlPopup = this.top();
        if (n != this.getPopupActionChoice().getID()) {
            SwdlApp.logHMI.log(10000000, "PopupHandler: ignore itemSelected( %1, %2 ) Event!", (long)n, (long)n2);
            return;
        }
        if (swdlPopup != null) {
            switch (n2) {
                case 2: {
                    this.progressDSIHandler.doHandleUserSelection(swdlPopup.popUpType, swdlPopup.id, 5);
                    break;
                }
                case 1: {
                    this.progressDSIHandler.doHandleUserSelection(swdlPopup.popUpType, swdlPopup.id, 3);
                    break;
                }
                case 4: {
                    SwdlApp.logHMI.log(1000000, "Trigger Aborting Download Screen!");
                    this.getInterruptCountdownLabel().setText("\n.");
                    Framework.getHMIService().fireSMEvent(0, 170080);
                    this.completeAbort();
                    this.disablePopups();
                    this.progressDSIHandler.doHandleUserSelection(swdlPopup.popUpType, swdlPopup.id, 2);
                    break;
                }
                case 3: {
                    this.progressDSIHandler.doHandleUserSelection(swdlPopup.popUpType, swdlPopup.id, 1);
                    break;
                }
                case 0: {
                    this.progressDSIHandler.doHandleUserSelection(swdlPopup.popUpType, swdlPopup.id, 4);
                    break;
                }
                case 5: {
                    this.progressDSIHandler.doHandleUserSelection(swdlPopup.popUpType, swdlPopup.id, 6);
                    break;
                }
                default: {
                    SwdlApp.logHMI.log(10000000, "PopupHandler: ignore itemSelected( %1, %2 ) Event!", (long)n, (long)n2);
                    return;
                }
            }
            swdlPopup.doHide();
        }
    }

    public void handleHKReturn() {
        SwdlApp.logHMI.log(1000000, 0x110115);
        SwdlPopup swdlPopup = this.top();
        if (swdlPopup != null) {
            this.progressDSIHandler.doHandleUserSelection(swdlPopup.popUpType, swdlPopup.id, hmiPopupDefaultReply[swdlPopup.popUpType]);
            swdlPopup.doHide();
        }
    }

    public void indicatePopUp(int n, String string, byte by, int n2, int n3, String string2) {
        SwdlApp.logHMI.log(1000000, 0x110116, (Object)string, (long)n, (long)by);
        SwdlApp.logHMI.log(1000000, 0x110117, (Object)string2, (long)n2, (long)n3);
        String string3 = string2;
        if (n == 8 || n == 5) {
            StringBuffer stringBuffer = new StringBuffer();
            StringTokenizer stringTokenizer = new StringTokenizer(string2, "&");
            String string4 = "";
            while (stringTokenizer.hasMoreTokens()) {
                stringBuffer.append(string4);
                stringBuffer.append(stringTokenizer.nextToken());
                string4 = ", ";
            }
            string3 = stringBuffer.toString();
        } else if (n == 7) {
            string3 = "\n" + string + "  " + n2 + "/" + n3;
        }
        if (n == 0 || n < 0 || n > 11) {
            SwdlApp.logHMI.log(100000, 0x110118, (long)n);
        } else if (n == 8) {
            SwdlApp.modelPool.swdlRestartApplicationLabel.setText(Utilities.formatMessage(PopupHandler.getPopupTemplateText(n), new String[]{"", string3}));
            Framework.getHMIService().fireSMEvent(0, 170026);
            this.indicateDismissPopUp(1, "");
        } else if (n == 10 && n2 == 0 && this.metainfoRetries < 15) {
            ++this.metainfoRetries;
            final String id = string;
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(2000L);
                    PopupHandler.this.progressDSIHandler.doHandleUserSelection(10, id, 3);
                }
            });
        } else if (this.allowPopups) {
            new SwdlPopup(n, string, by, n2, n3, string3).doShow();
        } else {
            SwdlApp.logHMI.log(100000, 0x110119);
        }
    }

    public void indicateDismissPopUp(int n, String string) {
        SwdlApp.logHMI.log(1000000, 0x11011A, (Object)string, (long)n);
        SwdlPopup swdlPopup = this.lookup(n, string);
        if (swdlPopup != null) {
            swdlPopup.doHide();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void indicateDismissAllPopUps(int n) {
        SwdlApp.logHMI.log(1000000, 0x11011B, (long)n);
        synchronized (de.audi.tghu.swdl.app.PopupHandler.SwdlPopup.class) {
            SwdlPopup swdlPopup = this.top();
            SwdlPopup swdlPopup2 = this.lookup(n);
            while (swdlPopup2 != null) {
                this.remove(swdlPopup2);
                swdlPopup2 = this.lookup(n);
            }
            this.updatePopUp(swdlPopup);
        }
    }

    public void popupHidden(int n) {
        if (n != 170004) {
            return;
        }
        SwdlApp.logHMI.log(1000000, 0x11011C, (long)n);
        SwdlApp.logHMI.log(10000000, 0x110111, (long)this.expectHide);
        if (this.expectHide > 0) {
            --this.expectHide;
        } else {
            SwdlApp.logHMI.log(100000, 0x11011D);
            SwdlPopup swdlPopup = this.top();
            if (swdlPopup != null) {
                this.progressDSIHandler.doHandleUserSelection(swdlPopup.popUpType, swdlPopup.id, hmiPopupDefaultReply[swdlPopup.popUpType]);
                this.remove(swdlPopup);
                this.updatePopUp(null);
            }
        }
    }

    public void popupRemoved(int n) {
    }

    public void popupVisible(int n) {
    }

    class SwdlPopup {
        int popUpType;
        String id;
        byte prio;
        int errorCode;
        int errorCodeDetail;
        String info;
        int hmiPopUpId;

        SwdlPopup(int n, String string, byte by, int n2, int n3, String string2) {
            this.popUpType = n;
            this.id = string;
            this.prio = by;
            this.errorCode = n2;
            this.errorCodeDetail = n3;
            this.info = string2;
            this.hmiPopUpId = 170004;
        }

        boolean isSingle() {
            return hmiPopupSingle[this.popUpType];
        }

        void replace(SwdlPopup swdlPopup) {
            this.errorCode = swdlPopup.errorCode;
            this.errorCodeDetail = swdlPopup.errorCodeDetail;
            this.info = swdlPopup.info;
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        void doShow() {
            if (this.hmiPopUpId != 0) {
                synchronized (de.audi.tghu.swdl.app.PopupHandler.SwdlPopup.class) {
                    SwdlPopup swdlPopup = PopupHandler.this.top();
                    SwdlPopup swdlPopup2 = null;
                    if (this.isSingle()) {
                        swdlPopup2 = PopupHandler.this.lookup(this.popUpType);
                    } else {
                        swdlPopup2 = PopupHandler.this.lookup(this.popUpType, this.id);
                    }
                    if (swdlPopup2 == null) {
                        PopupHandler.this.insert(this);
                        PopupHandler.this.updatePopUp(swdlPopup);
                    } else if (this.prio != swdlPopup2.prio) {
                        PopupHandler.this.remove(swdlPopup2);
                        PopupHandler.this.insert(this);
                        PopupHandler.this.updatePopUp(swdlPopup);
                    } else {
                        swdlPopup2.replace(this);
                        if (swdlPopup2 == swdlPopup) {
                            swdlPopup.update();
                        }
                    }
                }
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        void doHide() {
            if (this.hmiPopUpId != 0) {
                synchronized (de.audi.tghu.swdl.app.PopupHandler.SwdlPopup.class) {
                    SwdlPopup swdlPopup = PopupHandler.this.top();
                    PopupHandler.this.remove(this);
                    PopupHandler.this.updatePopUp(swdlPopup);
                }
            }
        }

        private void setSubTitle() {
            switch (this.popUpType) {
                case 0: {
                    PopupHandler.this.getPopupSubtitle().setText(PopupHandler.getI18nText(177207));
                    break;
                }
                case 1: {
                    PopupHandler.this.getPopupSubtitle().setText(PopupHandler.getI18nText(177210));
                    break;
                }
                case 2: {
                    PopupHandler.this.getPopupSubtitle().setText(PopupHandler.getI18nText(177211));
                    break;
                }
                case 3: {
                    PopupHandler.this.getPopupSubtitle().setText(PopupHandler.getI18nText(177212));
                    break;
                }
                case 4: {
                    PopupHandler.this.getPopupSubtitle().setText(PopupHandler.getI18nText(177213));
                    break;
                }
                case 5: {
                    PopupHandler.this.getPopupSubtitle().setText(PopupHandler.getI18nText(177214));
                    break;
                }
                case 6: {
                    PopupHandler.this.getPopupSubtitle().setText(PopupHandler.getI18nText(177215));
                    break;
                }
                case 7: {
                    PopupHandler.this.getPopupSubtitle().setText(PopupHandler.getI18nText(177216));
                    break;
                }
                case 8: {
                    PopupHandler.this.getPopupSubtitle().setText(PopupHandler.getI18nText(177207));
                    break;
                }
                case 9: {
                    PopupHandler.this.getPopupSubtitle().setText(PopupHandler.getI18nText(177208));
                    break;
                }
                case 10: {
                    PopupHandler.this.getPopupSubtitle().setText(PopupHandler.getI18nText(177208));
                    break;
                }
                case 11: {
                    PopupHandler.this.getPopupSubtitle().setText(PopupHandler.getI18nText(177209));
                    break;
                }
                default:
            }
        }

        private void setPopupText() {
            PopupHandler.this.getPopupTextLabel().setText(Utilities.formatMessage(PopupHandler.getPopupTemplateText(this.popUpType), new String[]{this.id, this.info, Integer.toString(this.errorCode), Integer.toString(this.errorCodeDetail)}));
        }

        private void enableButtons() {
            PopupHandler.this.getPopupActionChoice().setValue(hmiSelectDefaultButton[this.popUpType]);
            PopupHandler.this.getPopupSkipDeviceChoice().setValue(hmiPopupButtons[this.popUpType][0]);
            PopupHandler.this.getPopupInterruptChoice().setValue(hmiPopupButtons[this.popUpType][1]);
            PopupHandler.this.getPopupRetryChoice().setValue(hmiPopupButtons[this.popUpType][2]);
            PopupHandler.this.getPopupCancelChoice().setValue(hmiPopupButtons[this.popUpType][3]);
            PopupHandler.this.getPopupContinueChoice().setValue(hmiPopupButtons[this.popUpType][4]);
            PopupHandler.this.getPopupOkChoice().setValue(hmiPopupButtons[this.popUpType][5]);
        }

        void update() {
            this.setSubTitle();
            this.setPopupText();
            this.enableButtons();
        }

        void show() {
            this.update();
            Framework.getHMIService().showPopup(this.hmiPopUpId);
        }

        void hide() {
            Framework.getHMIService().removePopup(this.hmiPopUpId);
        }
    }
}

