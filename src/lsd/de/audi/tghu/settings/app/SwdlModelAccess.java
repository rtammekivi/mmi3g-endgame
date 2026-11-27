/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app;

import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.swdl.CustomerUpdateModelAccess;
import de.audi.tghu.settings.app.ModelAccess;

public class SwdlModelAccess
implements CustomerUpdateModelAccess {
    public ChoiceModelApp getReadingFinalizeInfoStateChoice() {
        return ModelAccess.getModels().dlCustReadingFinalizeInfoStateChoice;
    }

    public ChoiceModelApp getDirectJumpChoice() {
        return ModelAccess.getModels().dlCUstDirectJumpChoice;
    }

    public ChoiceModelApp getProgressStateChoice() {
        return ModelAccess.getModels().dlCustProgressStatusChoice;
    }

    public ListModelApp getDestinationList() {
        return ModelAccess.getModels().dlCustDestSelectList;
    }

    public ChoiceModelApp getPreselectedDestinationChoice() {
        return ModelAccess.getModels().dlCustDestSelectionChoice;
    }

    public ChoiceModelApp getPreselectedSourceChoice() {
        return ModelAccess.getModels().dlCustSourceSelectionChoice;
    }

    public ListModelApp getSourceList() {
        return ModelAccess.getModels().dlCustSourceList;
    }

    public ChoiceModelApp getReadingMetaInfoStateChoice() {
        return ModelAccess.getModels().dlCustReadingMetaInfoStateChoice;
    }

    public LabelModelApp getSourceMediumLabel() {
        return ModelAccess.getModels().dlCustMediaNameLabel;
    }

    public LabelModelApp getErrorLabel() {
        return ModelAccess.getModels().dlCustErrorLabel;
    }

    public ButtonModelApp getAbortErrorButton() {
        return null;
    }

    public LabelModelApp getUpdateNameLabel() {
        return ModelAccess.getModels().dlCustUpdateLabel;
    }

    public LabelModelApp getUpdateVersionLabel() {
        return ModelAccess.getModels().dlCustVersionInfoLabel;
    }

    public ButtonModelApp getAbortDownloadButton() {
        return ModelAccess.getModels().dlCustAbortUpdateButton;
    }

    public ButtonModelApp getStartDownloadButton() {
        return ModelAccess.getModels().dlCustStartUpdateButton;
    }

    public ChoiceModelApp getDownloadingStateChoice() {
        return ModelAccess.getModels().dlCustDownloadingStateChoice;
    }

    public ChoiceModelApp getProgressChoice() {
        return ModelAccess.getModels().dlCustProgressChoice;
    }

    public LabelModelApp getDisk1Label() {
        return ModelAccess.getModels().dlCustProgressDisk1Label;
    }

    public LabelModelApp getDisk2Label() {
        return ModelAccess.getModels().dlCustProgressDisk2Label;
    }

    public LabelModelApp getProgressErrorLabel() {
        return ModelAccess.getModels().dlCustProgressErrorLabel;
    }

    public ButtonModelApp getProgressErrorAbortButton() {
        return ModelAccess.getModels().dlCustProgressAbortButton;
    }

    public ButtonModelApp getProgressErrorRetryButton() {
        return ModelAccess.getModels().dlCustProgressRetryButton;
    }

    public LabelModelApp getProgressInterruptedLabel() {
        return ModelAccess.getModels().dlCustProgressInterruptedLabel;
    }

    public ButtonModelApp getInterruptAbortButton() {
        return ModelAccess.getModels().dlCustInterruptAbortButton;
    }

    public ButtonModelApp getInterruptContinueButton() {
        return ModelAccess.getModels().dlCustInterruptContinueButton;
    }

    public LabelModelApp getSummaryStatusLabel() {
        return ModelAccess.getModels().dlCustSummaryStatusLabel;
    }

    public LabelModelApp getSummaryVersionLabel() {
        return ModelAccess.getModels().dlCustSummaryVersionLabel;
    }
}

