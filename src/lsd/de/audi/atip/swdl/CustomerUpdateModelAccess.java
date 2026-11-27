/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.swdl;

import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;

public interface CustomerUpdateModelAccess {
    public ChoiceModelApp getDirectJumpChoice();

    public ChoiceModelApp getProgressStateChoice();

    public ListModelApp getSourceList();

    public ChoiceModelApp getPreselectedSourceChoice();

    public LabelModelApp getSourceMediumLabel();

    public ChoiceModelApp getReadingFinalizeInfoStateChoice();

    public ListModelApp getDestinationList();

    public ChoiceModelApp getPreselectedDestinationChoice();

    public ChoiceModelApp getReadingMetaInfoStateChoice();

    public LabelModelApp getErrorLabel();

    public ButtonModelApp getAbortErrorButton();

    public LabelModelApp getUpdateNameLabel();

    public LabelModelApp getUpdateVersionLabel();

    public ButtonModelApp getAbortDownloadButton();

    public ButtonModelApp getStartDownloadButton();

    public ChoiceModelApp getDownloadingStateChoice();

    public ChoiceModelApp getProgressChoice();

    public LabelModelApp getDisk1Label();

    public LabelModelApp getDisk2Label();

    public LabelModelApp getProgressErrorLabel();

    public ButtonModelApp getProgressErrorAbortButton();

    public ButtonModelApp getProgressErrorRetryButton();

    public LabelModelApp getProgressInterruptedLabel();

    public ButtonModelApp getInterruptAbortButton();

    public ButtonModelApp getInterruptContinueButton();

    public LabelModelApp getSummaryStatusLabel();

    public LabelModelApp getSummaryVersionLabel();
}

