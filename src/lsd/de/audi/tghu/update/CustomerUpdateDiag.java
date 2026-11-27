/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.update;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.hmi.model.ButtonModel;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.model.LabelModel;
import de.audi.atip.hmi.model.ListModel;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.swdl.CustomerUpdateModelAccess;
import de.audi.atip.sysapp.SysApp;
import de.audi.tghu.update.CustomerUpdateManager;

public class CustomerUpdateDiag
implements SwDiagnosisGateway {
    private static final String LANGUAGE_MANAGER_DIAG_NAME = "CustomerUpdateManager";
    private static final String GET_SWDL_ACTIVE = "SwdlActive";
    private static final String GET_CU_SOURCE_LIST = "CUSourceList";
    private static final String GET_CU_DESTINATION_LIST = "CUDestinationList";
    private static final String GET_CU_PRESELECTED_SOURCE = "CUPreselectedSource";
    private static final String GET_CU_PRESELECTED_DESTINATION = "CUPreselectedDestination";
    private static final String GET_CU_SOURCE_MEDIUM = "CUSourceMedium";
    private static final String START_CUSTOMER_DOWNLOAD = "StartCustomerDownload";
    private static final String START_CUSTOMER_NAVCOPY = "StartCustomerNavCopy";
    private static final String START_CUSTOMER_NAVACTIVATION = "StartCustomerNavActivation";
    private static final String SELECT_SOURCE = "SelectSourceMedium";
    private static final String SELECT_DESTINATION = "SelectDestinationMedium";
    private ListModel sourceList = new ListModel(0);
    private ChoiceModel sourcePreselection = new ChoiceModel(0);
    private ListModel destinationList = new ListModel(0);
    private ChoiceModel destinationPreselection = new ChoiceModel(0);
    private ChoiceModel readMetainfoState = new ChoiceModel(0);
    private ChoiceModel readFinalizeInfoState = new ChoiceModel(0);
    private ChoiceModel progressState = new ChoiceModel(0);
    private LabelModel sourceMediumLabel = new LabelModel(0);
    private LabelModel updateNameLabel = new LabelModel(0);
    private LabelModel updateVersionLabel = new LabelModel(0);
    private LabelModel errorLabel = new LabelModel(0);
    private ButtonModel updateAbortButton = new ButtonModel(0);
    private ButtonModel updateStartButton = new ButtonModel(0);
    private ButtonModel progressErrorRetryButton = new ButtonModel(0);
    private ButtonModel progressErrorAbortButton = new ButtonModel(0);
    private ButtonModel interruptContinueButton = new ButtonModel(0);
    private ButtonModel interruptAbortButton = new ButtonModel(0);
    private static final String[] KEYS = new String[]{"SwdlActive", "CUSourceList", "CUDestinationList", "CUPreselectedSource", "CUPreselectedDestination", "CUSourceMedium"};
    private static final String[] COMMANDS = new String[]{"StartCustomerDownload", "StartCustomerNavCopy", "StartCustomerNavActivation", "SelectSourceMedium", "SelectDestinationMedium"};

    public String[] getCommands() {
        return COMMANDS;
    }

    public int getId() {
        return 819;
    }

    public String[] getKeys() {
        return KEYS;
    }

    public String getName() {
        return LANGUAGE_MANAGER_DIAG_NAME;
    }

    public Object getValue(final String s) {
        if ("SwdlActive".equals(s)) {
            return "" + CustomerUpdateManager.getInstance().isSwdlActive();
        }
        if ("CUSourceList".equals(s)) {
            final StringBuffer sb = new StringBuffer();
            for (int length = this.sourceList.getLength(), i = 0; i < length; ++i) {
                sb.append(((TextListCell)this.sourceList.getCell(i, 0)).getText()).append("\n");
            }
            return sb.toString();
        }
        if ("CUDestinationList".equals(s)) {
            final StringBuffer sb2 = new StringBuffer();
            for (int length2 = this.destinationList.getLength(), j = 0; j < length2; ++j) {
                sb2.append(((TextListCell)this.destinationList.getCell(j, 0)).getText()).append("\n");
            }
            return sb2.toString();
        }
        if ("CUPreselectedSource".equals(s)) {
            return "Value: " + this.sourcePreselection.getValue() + " State: " + this.sourcePreselection.getStatus();
        }
        if ("CUPreselectedDestination".equals(s)) {
            return "Value: " + this.destinationPreselection.getValue() + " State: " + this.destinationPreselection.getStatus();
        }
        if ("CUSourceMedium".equals(s)) {
            return this.sourceMediumLabel.getText();
        }
        return null;
    }

    public int processCommand(String string, Object object) {
        if (START_CUSTOMER_DOWNLOAD.equals(string)) {
            CustomerUpdateManager.getInstance().setModelAccess(new CustomerUpdateModelAccess(){

                public ChoiceModelApp getReadingFinalizeInfoStateChoice() {
                    return CustomerUpdateDiag.this.readFinalizeInfoState;
                }

                public ChoiceModelApp getDirectJumpChoice() {
                    return null;
                }

                public ChoiceModelApp getProgressStateChoice() {
                    return CustomerUpdateDiag.this.progressState;
                }

                public ButtonModelApp getAbortErrorButton() {
                    return null;
                }

                public ButtonModelApp getInterruptAbortButton() {
                    return CustomerUpdateDiag.this.interruptAbortButton;
                }

                public ButtonModelApp getInterruptContinueButton() {
                    return CustomerUpdateDiag.this.interruptContinueButton;
                }

                public ButtonModelApp getProgressErrorAbortButton() {
                    return CustomerUpdateDiag.this.progressErrorAbortButton;
                }

                public LabelModelApp getProgressErrorLabel() {
                    return null;
                }

                public ButtonModelApp getProgressErrorRetryButton() {
                    return CustomerUpdateDiag.this.progressErrorRetryButton;
                }

                public LabelModelApp getProgressInterruptedLabel() {
                    return null;
                }

                public LabelModelApp getSummaryStatusLabel() {
                    return null;
                }

                public LabelModelApp getSummaryVersionLabel() {
                    return null;
                }

                public LabelModelApp getDisk1Label() {
                    return null;
                }

                public LabelModelApp getDisk2Label() {
                    return null;
                }

                public ChoiceModelApp getProgressChoice() {
                    return null;
                }

                public ChoiceModelApp getDownloadingStateChoice() {
                    return null;
                }

                public ListModelApp getSourceList() {
                    return CustomerUpdateDiag.this.sourceList;
                }

                public ChoiceModelApp getPreselectedSourceChoice() {
                    return CustomerUpdateDiag.this.sourcePreselection;
                }

                public ListModelApp getDestinationList() {
                    return CustomerUpdateDiag.this.destinationList;
                }

                public ChoiceModelApp getPreselectedDestinationChoice() {
                    return CustomerUpdateDiag.this.destinationPreselection;
                }

                public ChoiceModelApp getReadingMetaInfoStateChoice() {
                    return CustomerUpdateDiag.this.readMetainfoState;
                }

                public LabelModelApp getSourceMediumLabel() {
                    return CustomerUpdateDiag.this.sourceMediumLabel;
                }

                public ButtonModelApp getAbortDownloadButton() {
                    return CustomerUpdateDiag.this.updateAbortButton;
                }

                public LabelModelApp getErrorLabel() {
                    return CustomerUpdateDiag.this.errorLabel;
                }

                public ButtonModelApp getStartDownloadButton() {
                    return CustomerUpdateDiag.this.updateStartButton;
                }

                public LabelModelApp getUpdateNameLabel() {
                    return CustomerUpdateDiag.this.updateNameLabel;
                }

                public LabelModelApp getUpdateVersionLabel() {
                    return CustomerUpdateDiag.this.updateVersionLabel;
                }
            });
            CustomerUpdateManager.getInstance().startCustomerUpdate(false);
        }
        if (START_CUSTOMER_NAVCOPY.equals(string)) {
            CustomerUpdateManager.getInstance().setModelAccess(new CustomerUpdateModelAccess(){

                public ChoiceModelApp getReadingFinalizeInfoStateChoice() {
                    return CustomerUpdateDiag.this.readFinalizeInfoState;
                }

                public ChoiceModelApp getDirectJumpChoice() {
                    return null;
                }

                public ChoiceModelApp getProgressStateChoice() {
                    return CustomerUpdateDiag.this.progressState;
                }

                public ButtonModelApp getAbortErrorButton() {
                    return null;
                }

                public ButtonModelApp getInterruptAbortButton() {
                    return CustomerUpdateDiag.this.interruptAbortButton;
                }

                public ButtonModelApp getInterruptContinueButton() {
                    return CustomerUpdateDiag.this.interruptContinueButton;
                }

                public ButtonModelApp getProgressErrorAbortButton() {
                    return CustomerUpdateDiag.this.progressErrorAbortButton;
                }

                public LabelModelApp getProgressErrorLabel() {
                    return null;
                }

                public ButtonModelApp getProgressErrorRetryButton() {
                    return CustomerUpdateDiag.this.progressErrorRetryButton;
                }

                public LabelModelApp getProgressInterruptedLabel() {
                    return null;
                }

                public LabelModelApp getSummaryStatusLabel() {
                    return null;
                }

                public LabelModelApp getSummaryVersionLabel() {
                    return null;
                }

                public LabelModelApp getDisk1Label() {
                    return null;
                }

                public LabelModelApp getDisk2Label() {
                    return null;
                }

                public ChoiceModelApp getProgressChoice() {
                    return null;
                }

                public ChoiceModelApp getDownloadingStateChoice() {
                    return null;
                }

                public ListModelApp getSourceList() {
                    return CustomerUpdateDiag.this.sourceList;
                }

                public ChoiceModelApp getPreselectedSourceChoice() {
                    return CustomerUpdateDiag.this.sourcePreselection;
                }

                public ListModelApp getDestinationList() {
                    return CustomerUpdateDiag.this.destinationList;
                }

                public ChoiceModelApp getPreselectedDestinationChoice() {
                    return CustomerUpdateDiag.this.destinationPreselection;
                }

                public ChoiceModelApp getReadingMetaInfoStateChoice() {
                    return CustomerUpdateDiag.this.readMetainfoState;
                }

                public LabelModelApp getSourceMediumLabel() {
                    return CustomerUpdateDiag.this.sourceMediumLabel;
                }

                public ButtonModelApp getAbortDownloadButton() {
                    return CustomerUpdateDiag.this.updateAbortButton;
                }

                public LabelModelApp getErrorLabel() {
                    return CustomerUpdateDiag.this.errorLabel;
                }

                public ButtonModelApp getStartDownloadButton() {
                    return CustomerUpdateDiag.this.updateStartButton;
                }

                public LabelModelApp getUpdateNameLabel() {
                    return CustomerUpdateDiag.this.updateNameLabel;
                }

                public LabelModelApp getUpdateVersionLabel() {
                    return CustomerUpdateDiag.this.updateVersionLabel;
                }
            });
            CustomerUpdateManager.getInstance().startNavDBCopy();
            Framework.getCustomerUpdateManager().prepareJumpToCustomerUpdate();
            SysApp.getInstance().getModelBank().settingsLangInfoDirectJumpChoice.setValue(0);
            SysApp.getInstance().getModelBank().settingsLangInfoDirectJumpChoice.setValue(1);
        }
        if (START_CUSTOMER_NAVACTIVATION.equals(string)) {
            CustomerUpdateManager.getInstance().setModelAccess(new CustomerUpdateModelAccess(){

                public ChoiceModelApp getReadingFinalizeInfoStateChoice() {
                    return CustomerUpdateDiag.this.readFinalizeInfoState;
                }

                public ChoiceModelApp getDirectJumpChoice() {
                    return null;
                }

                public ChoiceModelApp getProgressStateChoice() {
                    return CustomerUpdateDiag.this.progressState;
                }

                public ButtonModelApp getAbortErrorButton() {
                    return null;
                }

                public ButtonModelApp getInterruptAbortButton() {
                    return CustomerUpdateDiag.this.interruptAbortButton;
                }

                public ButtonModelApp getInterruptContinueButton() {
                    return CustomerUpdateDiag.this.interruptContinueButton;
                }

                public ButtonModelApp getProgressErrorAbortButton() {
                    return CustomerUpdateDiag.this.progressErrorAbortButton;
                }

                public LabelModelApp getProgressErrorLabel() {
                    return null;
                }

                public ButtonModelApp getProgressErrorRetryButton() {
                    return CustomerUpdateDiag.this.progressErrorRetryButton;
                }

                public LabelModelApp getProgressInterruptedLabel() {
                    return null;
                }

                public LabelModelApp getSummaryStatusLabel() {
                    return null;
                }

                public LabelModelApp getSummaryVersionLabel() {
                    return null;
                }

                public LabelModelApp getDisk1Label() {
                    return null;
                }

                public LabelModelApp getDisk2Label() {
                    return null;
                }

                public ChoiceModelApp getProgressChoice() {
                    return null;
                }

                public ChoiceModelApp getDownloadingStateChoice() {
                    return null;
                }

                public ListModelApp getSourceList() {
                    return CustomerUpdateDiag.this.sourceList;
                }

                public ChoiceModelApp getPreselectedSourceChoice() {
                    return CustomerUpdateDiag.this.sourcePreselection;
                }

                public ListModelApp getDestinationList() {
                    return CustomerUpdateDiag.this.destinationList;
                }

                public ChoiceModelApp getPreselectedDestinationChoice() {
                    return CustomerUpdateDiag.this.destinationPreselection;
                }

                public ChoiceModelApp getReadingMetaInfoStateChoice() {
                    return CustomerUpdateDiag.this.readMetainfoState;
                }

                public LabelModelApp getSourceMediumLabel() {
                    return CustomerUpdateDiag.this.sourceMediumLabel;
                }

                public ButtonModelApp getAbortDownloadButton() {
                    return CustomerUpdateDiag.this.updateAbortButton;
                }

                public LabelModelApp getErrorLabel() {
                    return CustomerUpdateDiag.this.errorLabel;
                }

                public ButtonModelApp getStartDownloadButton() {
                    return CustomerUpdateDiag.this.updateStartButton;
                }

                public LabelModelApp getUpdateNameLabel() {
                    return CustomerUpdateDiag.this.updateNameLabel;
                }

                public LabelModelApp getUpdateVersionLabel() {
                    return CustomerUpdateDiag.this.updateVersionLabel;
                }
            });
            CustomerUpdateManager.getInstance().activateNavDB("/fs/sd0");
        } else if (SELECT_SOURCE.equals(string)) {
            int n = 0;
            try {
                n = Integer.parseInt((String)object);
            }
            catch (NumberFormatException numberFormatException) {
                n = 0;
            }
            this.sourceList.itemSelected(n, 0);
        } else if (SELECT_DESTINATION.equals(string)) {
            int n = 0;
            try {
                n = Integer.parseInt((String)object);
            }
            catch (NumberFormatException numberFormatException) {
                n = 0;
            }
            this.destinationList.itemSelected(n, 0);
        }
        return 0;
    }
}

