/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app;

import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.GCFList;
import de.audi.tghu.addressbook.app.common.ADBPhoneUtils;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.SetupListener;
import org.dsi.ifc.telephone.CFData2;
import org.dsi.ifc.telephone.CWResult;
import org.dsi.ifc.telephone.FACData2;
import org.dsi.ifc.telephone.SuppServiceResponseStruct;

class USSDHandler {
    private LogChannel set;
    private LogChannel phone;

    USSDHandler(LogChannel logChannel, LogChannel logChannel2) {
        this.set = logChannel;
        this.phone = logChannel2;
        this.set.log(10000000, 197989);
    }

    void responseFacilityLockSSD(final FACData2[] array, final int n) {
        this.phone.log(10000000, 197990, GCFList.arrayToString(array, false), n);
        if (n != 0 || array == null) {
            this.phone.log(10000000, 197991);
            ModelAccess.setSupplServiceRequestStateModel(1, -1);
            return;
        }
        ModelAccess.setCallBarringModelsAll(this.getCBValue(0));
        for (int length = array.length, i = 0; i < length; ++i) {
            final int telFacility = array[i].getTelFacility();
            final int telFACStatus = array[i].getTelFACStatus();
            switch (telFacility) {
                case 6: {
                    ModelAccess.setCallBarringModelsAll(this.getCBValue(telFACStatus));
                    break;
                }
                case 8: {
                    ModelAccess.setCallBarringModelsAllIncoming(this.getCBValue(telFACStatus));
                    break;
                }
                case 7: {
                    ModelAccess.setCallBarringModelsAllOutgoing(this.getCBValue(telFACStatus));
                    break;
                }
                case 1: {
                    ModelAccess.setCallBarringModelsSpeechAllOutgoing(this.getCBValue(telFACStatus));
                    break;
                }
                case 4: {
                    ModelAccess.setCallBarringModelsSpeechAllIncoming(this.getCBValue(telFACStatus));
                    break;
                }
                case 5: {
                    ModelAccess.setCallBarringModelsSpeechIncomingAbroad(this.getCBValue(telFACStatus));
                    break;
                }
                case 2: {
                    ModelAccess.setCallBarringModelsSpeechOutgoingInternational(this.getCBValue(telFACStatus));
                    break;
                }
                case 3: {
                    ModelAccess.setCallBarringModelsSpeechOutgoingInternationalAbroad(this.getCBValue(telFACStatus));
                    break;
                }
                case 0:
                case 12:
                default: {
                    this.phone.log(100000, 197992, telFacility);
                    break;
                }
            }
        }
        this.phone.log(10000000, 197993);
        ModelAccess.setSupplServiceResultModel(4);
        ModelAccess.setSupplServiceRequestStateModel(1, 1);
    }

    void responseCallForward(CFData2[] cFData2Array) {
        if (cFData2Array == null) {
            this.set.log(10000, 197994);
            return;
        }
        int n = SetupListener.getInstance().getCallDivertingMode();
        int n2 = SetupListener.getInstance().getCallDivertingAccessMode();
        this.set.log(10000000, 197995, (long)n, (long)n2);
        if (n == 0) {
            this.handleCallDivertingAll(cFData2Array, n2);
            return;
        }
        short s = SetupListener.getInstance().retrieveTelClassForDiverting();
        this.phone.log(10000000, 197996, (long)s);
        CFData2 cFData2 = this.findFirstCFData(cFData2Array, s);
        int n3 = cFData2.getTelCFStatus();
        int n4 = cFData2.getTelCFCondition();
        String string = cFData2.getTelCFNumber();
        switch (n) {
            case 3: {
                this.handleCallDiverting(n3, s, n4, string, 1, 1, n2);
                break;
            }
            case 1: {
                this.handleCallDiverting(n3, s, n4, string, 2, 0, n2);
                break;
            }
            case 4: {
                this.handleCallDiverting(n3, s, n4, string, 4, 0, n2);
                break;
            }
            case 6: {
                this.handleCallDiverting(n3, s, n4, string, 1, 2, n2);
                break;
            }
            case 5: {
                this.handleCallDiverting(n3, s, n4, string, 1, 3, n2);
                break;
            }
            case 2: {
                this.handleCallDiverting(n3, s, n4, string, 1, 0, n2);
                break;
            }
            default: {
                this.set.log(10000, 197997, (long)n);
            }
        }
    }

    private void handleCallDivertingAll(CFData2[] cFData2Array, int n) {
        this.set.log(10000000, 197998, (long)n);
        if (n != 4) {
            this.set.log(10000, 197999, (long)n);
            ModelAccess.setCallDivertingStateModel(2, -1);
            return;
        }
        CFData2 cFData2 = this.findFirstCFData(cFData2Array, (short)1);
        CFData2 cFData22 = this.findFirstCFData(cFData2Array, (short)2);
        CFData2 cFData23 = this.findFirstCFData(cFData2Array, (short)4);
        int n2 = 4;
        int n3 = 0;
        boolean bl;
        bl = this.checkCFData(cFData2, n2, n3) && this.checkCFData(cFData22, n2, n3) && this.checkCFData(cFData23, n2, n3);
        if (!bl) {
            ModelAccess.setCallDivertingStateModel(2, -1);
            return;
        }
        this.setCallDivertingModels(n3, "", n);
    }

    private boolean checkCFData(CFData2 cFData2, int n, int n2) {
        this.set.log(10000000, 198000, (Object)cFData2, (long)n, (long)n2);
        if (cFData2 == null) {
            this.set.log(10000, 198001);
            return false;
        }
        int n3 = cFData2.getTelCFCondition();
        if (n3 != n) {
            this.set.log(100000, 198002, (long)n3);
            return false;
        }
        int n4 = cFData2.getTelCFStatus();
        if (n4 != n2) {
            this.set.log(100000, 198003, (long)n4);
            return false;
        }
        return true;
    }

    private void handleCallDiverting(int n, int n2, int n3, String string, int n4, int n5, int n6) {
        this.set.log(10000000, 198004, (long)n, (long)n2, (long)n3);
        this.set.log(10000000, 198005, (Object)string);
        boolean bl = false;
        if (n2 != n4) {
            this.set.log(10000, 198006, (long)n2);
            bl = true;
        }
        if (n3 != n5) {
            this.set.log(10000, 198007, (long)n3);
            bl = true;
        }
        if (bl) {
            ModelAccess.setCallDivertingStateModel(2, -1);
            return;
        }
        this.setCallDivertingModels(n, string, n6);
    }

    private void setCallDivertingModels(int n, String string, int n2) {
        this.set.log(10000000, 198008, (long)n, (long)n2);
        block0 : switch (n2) {
            case 3: {
                switch (n) {
                    case 1: {
                        ModelAccess.setDivertMessageNumberModel(string);
                        ModelAccess.setCallDivertingStateModel(1, 1);
                        break block0;
                    }
                    case 0: {
                        ModelAccess.setCallDivertingStateModel(2, 0);
                        break block0;
                    }
                }
                this.set.log(100000, 198009, (long)n);
                break;
            }
            case 4: {
                switch (n) {
                    case 1: {
                        ModelAccess.setCallDivertingStateModel(2, 0);
                        break block0;
                    }
                    case 0: {
                        ModelAccess.setCallDivertingStateModel(1, 1);
                        break block0;
                    }
                }
                this.set.log(100000, 198009, (long)n);
                break;
            }
            case 2: {
                switch (n) {
                    case 1: {
                        ModelAccess.setDivertMessageNumberModel(string);
                        ModelAccess.setCallDivertingStateModel(1, 1);
                        break block0;
                    }
                    case 0: {
                        ModelAccess.setCallDivertingStateModel(1, -1);
                        break block0;
                    }
                }
                ModelAccess.setCallDivertingStateModel(2, 0);
                this.set.log(100000, 198009, (long)n);
                break;
            }
            default: {
                this.set.log(10000, 198010, (long)n2);
            }
        }
    }

    void responseCallWaiting(CWResult[] cWResultArray) {
        CWResult cWResult = this.findFirstCWData(cWResultArray, (short)1);
        if (cWResult == null) {
            this.set.log(10000, 198011);
            return;
        }
        int n = SetupListener.getInstance().getCallWaitingMode();
        short s = cWResult.getTelClass();
        int n2 = cWResult.getTelCWStatus();
        if (s != 1) {
            this.set.log(10000, 198012, (long)s);
            this.handleErrorCallWaiting(n);
            return;
        }
        this.setCallWaitingModels(n, n2);
    }

    void handleErrorCallWaiting(int n) {
        this.set.log(10000000, 198013, (long)n);
        switch (n) {
            case 1: {
                ModelAccess.setCallWaitingActivateModel(2, -1);
                break;
            }
            case 0: {
                ModelAccess.setCallWaitingDeactivateModel(2, -1);
                break;
            }
            case 2: {
                ModelAccess.setCallWaitingCheckModel(2, -1);
                break;
            }
            default: {
                this.set.log(10000, 198014, (long)n);
            }
        }
    }

    private void setCallWaitingModels(int n, int n2) {
        this.set.log(10000000, 198015, (long)n, (long)n2);
        block0 : switch (n) {
            case 1: {
                switch (n2) {
                    case 1: {
                        ModelAccess.setCallWaitingActivateModel(1, 1);
                        break block0;
                    }
                    case 0: {
                        ModelAccess.setCallWaitingActivateModel(2, 0);
                        break block0;
                    }
                }
                this.set.log(100000, 198016, (long)n2);
                break;
            }
            case 0: {
                switch (n2) {
                    case 1: {
                        ModelAccess.setCallWaitingDeactivateModel(2, 0);
                        break block0;
                    }
                    case 0: {
                        ModelAccess.setCallWaitingDeactivateModel(1, 1);
                        break block0;
                    }
                }
                this.set.log(100000, 198016, (long)n2);
                break;
            }
            case 2: {
                switch (n2) {
                    case 1: {
                        ModelAccess.setCallWaitingCheckModel(1, 1);
                        break block0;
                    }
                    case 0: {
                        ModelAccess.setCallWaitingCheckModel(1, -1);
                        break block0;
                    }
                }
                ModelAccess.setCallWaitingCheckModel(2, 0);
                this.set.log(100000, 198016, (long)n2);
                break;
            }
            default: {
                this.set.log(10000, 198017, (long)n);
            }
        }
    }

    void responseCLIRSSD(int n, int n2, int n3) {
        this.phone.log(10000000, 198018, (long)n, (long)n2, (long)n3);
        if (n3 != 0) {
            this.phone.log(10000000, 198019);
            ModelAccess.setSupplServiceRequestStateModel(1, -1);
            return;
        }
        ModelAccess.setOwnNumberSendingModel(this.getCLIRValue(n, n2));
        this.phone.log(10000000, 198020);
        ModelAccess.setSupplServiceResultModel(5);
        ModelAccess.setSupplServiceRequestStateModel(1, 1);
    }

    void responseCallForwardSSD(final CFData2[] array, final int n) {
        this.phone.log(10000000, 198021, GCFList.arrayToString(array, false), n);
        if (n != 0 || array == null) {
            this.phone.log(10000000, 198022);
            ModelAccess.setSupplServiceRequestStateModel(1, -1);
            return;
        }
        ModelAccess.initCallForwardingModels();
        for (int length = array.length, i = 0; i < length; ++i) {
            final int telCFCondition = array[i].getTelCFCondition();
            final int telCFStatus = array[i].getTelCFStatus();
            final short telClass = array[i].getTelClass();
            switch (telCFCondition) {
                case 5: {
                    this.handleCallForwardAllConditional(telCFStatus, telClass);
                    break;
                }
                case 4: {
                    this.handleCallForwardAll(telCFStatus, telClass);
                    break;
                }
                case 1: {
                    this.handleCallForwardBusy(telCFStatus, telClass);
                    break;
                }
                case 2: {
                    this.handleCallForwardNoReply(telCFStatus, telClass);
                    break;
                }
                case 3: {
                    this.handleCallForwardUnreachable(telCFStatus, telClass);
                    break;
                }
                case 0: {
                    this.handleCallForwardUnconditional(telCFStatus, telClass);
                    break;
                }
                default: {
                    this.phone.log(100000, 198023, telCFCondition);
                    break;
                }
            }
        }
        this.phone.log(10000000, 198024);
        ModelAccess.setSupplServiceResultModel(3);
        ModelAccess.setSupplServiceRequestStateModel(1, 1);
    }

    private void handleCallForwardAllConditional(int n, int n2) {
        switch (n2) {
            case 2: {
                ModelAccess.setCallForwardingModelsConditionalData(this.getCFValue(n));
                break;
            }
            case 4: {
                ModelAccess.setCallForwardingModelsConditionalFax(this.getCFValue(n));
                break;
            }
            case 8: {
                ModelAccess.setCallForwardingModelsConditionalSMS(this.getCFValue(n));
                break;
            }
            case 1: {
                ModelAccess.setCallForwardingModelsConditionalSpeech(this.getCFValue(n));
                break;
            }
            case 255: {
                ModelAccess.setCallForwardingModelsConditionalAll(this.getCFValue(n));
                break;
            }
            default: {
                this.phone.log(100000, 198025, (long)n2);
            }
        }
    }

    private void handleCallForwardAll(int n, int n2) {
        switch (n2) {
            case 2: {
                ModelAccess.setCallForwardDataAllModel(this.getCFValue(n));
                break;
            }
            case 4: {
                ModelAccess.setCallForwardFaxAllModel(this.getCFValue(n));
                break;
            }
            case 8: {
                ModelAccess.setCallForwardSMSAllModel(this.getCFValue(n));
                break;
            }
            case 1: {
                ModelAccess.setCallForwardSpeechAllModel(this.getCFValue(n));
                break;
            }
            case 255: {
                ModelAccess.setCallForwardingModelsAll(this.getCFValue(n));
                break;
            }
            default: {
                this.phone.log(100000, 198026, (long)n2);
            }
        }
    }

    private void handleCallForwardBusy(int n, int n2) {
        switch (n2) {
            case 2: {
                ModelAccess.setCallForwardDataBusyModel(this.getCFValue(n));
                break;
            }
            case 4: {
                ModelAccess.setCallForwardFaxBusyModel(this.getCFValue(n));
                break;
            }
            case 8: {
                ModelAccess.setCallForwardSMSBusyModel(this.getCFValue(n));
                break;
            }
            case 1: {
                ModelAccess.setCallForwardSpeechBusyModel(this.getCFValue(n));
                break;
            }
            case 255: {
                ModelAccess.setCallForwardingModelsAllBusy(this.getCFValue(n));
                break;
            }
            default: {
                this.phone.log(100000, 198027, (long)n2);
            }
        }
    }

    private void handleCallForwardNoReply(int n, int n2) {
        switch (n2) {
            case 2: {
                ModelAccess.setCallForwardDataNoAnswerModel(this.getCFValue(n));
                break;
            }
            case 4: {
                ModelAccess.setCallForwardFaxNoAnswerModel(this.getCFValue(n));
                break;
            }
            case 8: {
                ModelAccess.setCallForwardSMSNoAnswerModel(this.getCFValue(n));
                break;
            }
            case 1: {
                ModelAccess.setCallForwardSpeechNoAnswerModel(this.getCFValue(n));
                break;
            }
            case 255: {
                ModelAccess.setCallForwardingModelsAllNoAnswer(this.getCFValue(n));
                break;
            }
            default: {
                this.phone.log(100000, 198028, (long)n2);
            }
        }
    }

    private void handleCallForwardUnconditional(int n, int n2) {
        switch (n2) {
            case 2: {
                ModelAccess.setCallForwardingModelsUnconditionalData(this.getCFValue(n));
                break;
            }
            case 4: {
                ModelAccess.setCallForwardingModelsUnconditionalFax(this.getCFValue(n));
                break;
            }
            case 8: {
                ModelAccess.setCallForwardingModelsUnconditionalSMS(this.getCFValue(n));
                break;
            }
            case 1: {
                ModelAccess.setCallForwardingModelsUnconditionalSpeech(this.getCFValue(n));
                break;
            }
            case 255: {
                ModelAccess.setCallForwardingModelsAll(this.getCFValue(n));
                break;
            }
            default: {
                this.phone.log(100000, 198029, (long)n2);
            }
        }
    }

    private void handleCallForwardUnreachable(int n, int n2) {
        switch (n2) {
            case 2: {
                ModelAccess.setCallForwardDataUnreachableModel(this.getCFValue(n));
                break;
            }
            case 4: {
                ModelAccess.setCallForwardFaxUnreachableModel(this.getCFValue(n));
                break;
            }
            case 8: {
                ModelAccess.setCallForwardSMSUnreachableModel(this.getCFValue(n));
                break;
            }
            case 1: {
                ModelAccess.setCallForwardSpeechUnreachableModel(this.getCFValue(n));
                break;
            }
            case 255: {
                ModelAccess.setCallForwardingModelsAllUnreachable(this.getCFValue(n));
                break;
            }
            default: {
                this.phone.log(100000, 198030, (long)n2);
            }
        }
    }

    void responseCallWaitingSSD(final CWResult[] array, final int n) {
        this.phone.log(10000000, 198031, GCFList.arrayToString(array, false), n);
        if (n != 0 || array == null) {
            this.phone.log(10000000, 198032);
            ModelAccess.setSupplServiceRequestStateModel(1, -1);
            return;
        }
        ModelAccess.setCallWaitingModels();
        for (int length = array.length, i = 0; i < length; ++i) {
            final short telClass = array[i].getTelClass();
            final int telCWStatus = array[i].getTelCWStatus();
            switch (telClass) {
                case 2: {
                    ModelAccess.setCallWaitingDataModel(this.getCWValue(telCWStatus));
                    break;
                }
                case 4: {
                    ModelAccess.setCallWaitingFaxModel(this.getCWValue(telCWStatus));
                    break;
                }
                case 8: {
                    ModelAccess.setCallWaitingSMSModel(this.getCWValue(telCWStatus));
                    break;
                }
                case 1: {
                    ModelAccess.setCallWaitingSpeechModel(this.getCWValue(telCWStatus));
                    break;
                }
                default: {
                    this.phone.log(100000, 198033, telClass);
                    break;
                }
            }
        }
        this.phone.log(10000000, 198034);
        ModelAccess.setSupplServiceResultModel(2);
        ModelAccess.setSupplServiceRequestStateModel(1, 1);
    }

    void responseCLIR(int n, int n2, int n3) {
        int n4 = SetupListener.getInstance().getCLIRAccessMode();
        this.set.log(10000000, 198035, (long)n4);
        if (n3 != 0 || n != n4 && n4 != 3) {
            this.set.log(10000000, 198036, (long)n);
            this.handleErrorCLIR(n4);
            return;
        }
        this.setNumberSendingModels(n4, n, n2);
    }

    private void setNumberSendingModels(int n, int n2, int n3) {
        this.set.log(10000000, 198037, (long)n, (long)n2, (long)n3);
        switch (n) {
            case 1: {
                this.setNumberSendingDeactivateModel(this.getNumberSendingDeactivateState(n2, n3));
                break;
            }
            case 2: {
                this.setNumberSendingActivateModel(this.getNumberSendingActivateAndNetworkState(n2, n3));
                break;
            }
            case 0: {
                this.setNumberSendingNetworkModel(this.getNumberSendingActivateAndNetworkState(n2, n3));
                break;
            }
            case 3: {
                ModelAccess.setNumberCheckResultModel(this.getNumberSendingCheckState(n2, n3));
                ModelAccess.setOwnNumberSendingCheckModel(1, 1);
                break;
            }
            default: {
                this.set.log(10000, 198038, (long)n);
            }
        }
    }

    private boolean getNumberSendingActivateAndNetworkState(int n, int n2) {
        switch (n) {
            case 1: {
                return false;
            }
            case 2: {
                return true;
            }
            case 0: {
                switch (n2) {
                    case 1: 
                    case 4: {
                        return false;
                    }
                    case 0: 
                    case 3: {
                        return true;
                    }
                }
                this.set.log(100000, 198039, (long)n2);
                break;
            }
            default: {
                this.set.log(100000, 198040, (long)n);
            }
        }
        return false;
    }

    private boolean getNumberSendingDeactivateState(int n, int n2) {
        switch (n) {
            case 1: {
                return true;
            }
            case 2: {
                return false;
            }
            case 0: {
                switch (n2) {
                    case 1: 
                    case 4: {
                        return true;
                    }
                    case 0: 
                    case 3: {
                        return false;
                    }
                }
                this.set.log(100000, 198041, (long)n2);
                break;
            }
            default: {
                this.set.log(100000, 198042, (long)n);
            }
        }
        return false;
    }

    private int getNumberSendingCheckState(int n, int n2) {
        switch (n) {
            case 1: {
                return 3;
            }
            case 2: {
                return 0;
            }
            case 0: {
                switch (n2) {
                    case 0: 
                    case 1: 
                    case 3: 
                    case 4: {
                        return 1;
                    }
                }
                this.set.log(100000, 198043, (long)n2);
                break;
            }
            default: {
                this.set.log(100000, 198044, (long)n);
            }
        }
        return 2;
    }

    private void setNumberSendingActivateModel(boolean bl) {
        if (bl) {
            ModelAccess.setOwnNumberSendingActivateModel(1, 1);
        } else {
            ModelAccess.setOwnNumberSendingActivateModel(2, 0);
        }
    }

    private void setNumberSendingDeactivateModel(boolean bl) {
        if (bl) {
            ModelAccess.setOwnNumberSendingDeactivateModel(1, 1);
        } else {
            ModelAccess.setOwnNumberSendingDeactivateModel(2, 0);
        }
    }

    private void setNumberSendingNetworkModel(boolean bl) {
        if (bl) {
            ModelAccess.setOwnNumberSendingNetworkModel(1, 1);
        } else {
            ModelAccess.setOwnNumberSendingNetworkModel(2, 0);
        }
    }

    private void handleErrorCLIR(int n) {
        this.set.log(10000000, 198045, (long)n);
        switch (n) {
            case 0: {
                ModelAccess.setOwnNumberSendingNetworkModel(2, -1);
                break;
            }
            case 1: {
                ModelAccess.setOwnNumberSendingDeactivateModel(2, -1);
                break;
            }
            case 2: {
                ModelAccess.setOwnNumberSendingActivateModel(2, -1);
                break;
            }
            case 3: {
                ModelAccess.setNumberCheckResultModel(2);
                ModelAccess.setOwnNumberSendingCheckModel(1, 1);
                break;
            }
            default: {
                this.set.log(10000, 198046, (long)n);
            }
        }
    }

    void responseFacilityLock(FACData2[] fACData2Array, int n) {
        FACData2 fACData2 = this.findFirstFACData(fACData2Array, (short)1);
        int n2 = fACData2 != null ? fACData2.getTelFACStatus() : 0;
        SetupListener setupListener = SetupListener.getInstance();
        int n3 = setupListener.getFacilityLockMode();
        switch (n3) {
            case 1: {
                this.setCallBarringModels(n2);
                break;
            }
            case 0: {
                setupListener.responseActivatePIN(n2, n);
                break;
            }
            default: {
                this.set.log(100000, 198047, (long)n3);
            }
        }
        setupListener.setFacilityLockMode(-1);
    }

    private void setCallBarringModels(int n) {
        int n2 = SetupListener.getInstance().getCallBarringAccessMode();
        block0 : switch (n2) {
            case 0: {
                switch (n) {
                    case 1: {
                        ModelAccess.setCallBarringActivateModel(1, 1);
                        break block0;
                    }
                    case 0: {
                        ModelAccess.setCallBarringActivateModel(2, 0);
                        break block0;
                    }
                }
                this.set.log(100000, 198048, (long)n);
                break;
            }
            case 1: {
                switch (n) {
                    case 1: {
                        ModelAccess.setCallBarringCancelModel(2, 0);
                        break block0;
                    }
                    case 0: {
                        ModelAccess.setCallBarringCancelModel(1, 1);
                        break block0;
                    }
                }
                this.set.log(100000, 198048, (long)n);
                break;
            }
            case 2: {
                switch (n) {
                    case 1: {
                        ModelAccess.setCallBarringCheckModel(1, 1);
                        break block0;
                    }
                    case 0: {
                        ModelAccess.setCallBarringCheckModel(1, -1);
                        break block0;
                    }
                }
                ModelAccess.setCallBarringCheckModel(2, 0);
                this.set.log(100000, 198048, (long)n);
                break;
            }
            default: {
                this.set.log(10000, 198049, (long)n2);
            }
        }
    }

    void responseUSSD(SuppServiceResponseStruct suppServiceResponseStruct, int n) {
        this.set.log(10000000, 198050, (long)n);
        if (n != 0 || suppServiceResponseStruct == null) {
            this.set.log(100000, 198051);
            this.setUSSDModels(false, null);
            return;
        }
        int n2 = suppServiceResponseStruct.getTelServiceStat();
        this.set.log(10000000, 198052, (long)n2);
        switch (n2) {
            case 0: 
            case 1: 
            case 3: {
                this.set.log(10000000, 198053);
                String string = suppServiceResponseStruct.getTelResponseText();
                if (string == null || string.equals("")) {
                    string = null;
                    this.set.log(100000, 198054);
                }
                this.setUSSDModels(true, string);
                break;
            }
            case 5: {
                this.set.log(10000000, 198055);
                this.setUSSDModels(false, null);
                break;
            }
            case 4: {
                this.set.log(10000000, 198056);
                this.setUSSDModels(false, null);
                break;
            }
            case 2: {
                this.set.log(10000000, 198057);
                this.setUSSDModels(false, null);
                break;
            }
            default: {
                this.set.log(100000, 198058, (long)n2);
                this.setUSSDModels(false, null);
            }
        }
    }

    private void setUSSDModels(boolean bl, String string) {
        this.set.log(10000000, 198059, bl, (Object)string);
        if (bl) {
            if (string == null) {
                this.set.log(10000000, 198060);
                ModelAccess.setSupplServiceResultModel(0);
            } else {
                this.set.log(10000000, 198061);
                ModelAccess.setSupplServiceResultLabelModel(ADBPhoneUtils.encode(string));
                ModelAccess.setSupplServiceResultModel(1);
            }
            ModelAccess.setSupplServiceRequestStateModel(1, 1);
        } else {
            this.set.log(10000000, 198062);
            ModelAccess.setSupplServiceRequestStateModel(1, -1);
        }
    }

    private FACData2 findFirstFACData(final FACData2[] array, final short n) {
        if (array == null) {
            this.set.log(100000, 198063);
            return null;
        }
        for (int length = array.length, i = 0; i < length; ++i) {
            if (array[i].getTelClass() == n) {
                return array[i];
            }
        }
        return null;
    }

    private CFData2 findFirstCFData(final CFData2[] array, final short n) {
        for (int length = array.length, i = 0; i < length; ++i) {
            if (array[i].getTelClass() == n) {
                return array[i];
            }
        }
        return null;
    }

    private CWResult findFirstCWData(final CWResult[] array, final short n) {
        for (int length = array.length, i = 0; i < length; ++i) {
            if (array[i].getTelClass() == n) {
                return array[i];
            }
        }
        return null;
    }

    private int getCBValue(int n) {
        switch (n) {
            case 1: {
                return 1;
            }
            case 0: {
                return 0;
            }
        }
        this.phone.log(100000, 198064, (long)n);
        return 0;
    }

    private int getCFValue(int n) {
        switch (n) {
            case 1: {
                return 1;
            }
            case 0: {
                return 0;
            }
        }
        this.set.log(100000, 198065, (long)n);
        return 0;
    }

    private int getCWValue(int n) {
        switch (n) {
            case 1: {
                return 1;
            }
            case 0: {
                return 0;
            }
        }
        this.set.log(100000, 198066, (long)n);
        return 0;
    }

    private int getCLIRValue(int n, int n2) {
        this.set.log(10000000, 198067, (long)n, (long)n2);
        switch (n) {
            case 1: {
                this.set.log(10000000, 198068);
                return 1;
            }
            case 2: {
                this.set.log(10000000, 198069);
                return 0;
            }
            case 0: {
                switch (n2) {
                    case 3: 
                    case 4: {
                        this.set.log(10000000, 198070);
                        return 2;
                    }
                    case 0: {
                        this.set.log(10000000, 198071);
                        return 1;
                    }
                    case 1: {
                        this.set.log(10000000, 198072);
                        return 0;
                    }
                }
                this.set.log(100000, 198073, (long)n2);
            }
        }
        this.phone.log(100000, 198074, (long)n);
        return 0;
    }
}

