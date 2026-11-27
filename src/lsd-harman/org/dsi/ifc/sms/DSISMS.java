/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sms;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSISMS
extends DSIGlobal {
    public static final int VERSION_MAJOR = 4;
    public static final int VERSION_MINOR = 1;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_SMINDICATION = 1;
    public static final int ATTR_SMSSETTINGS = 2;
    public static final int ATTR_SMSTORAGES = 3;
    public static final int ATTR_SMLIST = 4;
    public static final int ATTR_SMOVERFLOWINDICATION = 5;
    public static final int ATTR_SMSCONNECTED = 6;
    public static final int ATTR_SMCENTERNUMBER = 7;
    public static final int SMENCODING_GSM_7BIT = 0;
    public static final int SMENCODING_UCS2 = 1;
    public static final int SMRESULT_RESULT_OK = 0;
    public static final int SMRESULT_ERROR_GENERAL = 1;
    public static final int SMRESULT_ERROR_PHONE = 2;
    public static final int SMRESULT_ERROR_SIM = 3;
    public static final int SMRESULT_ERROR_NETWORK = 4;
    public static final int SMRESULT_ERROR_NOT_DELIVERED = 5;
    public static final int SMRESULT_ERROR_NOT_STORED = 6;
    public static final int SMDELIVERYREPORT_ON = 1;
    public static final int SMDELIVERYREPORT_OFF = 0;
    public static final int SMINDICATION_NO_UNREAD = 0;
    public static final int SMINDICATION_NEW = 1;
    public static final int SMINDICATION_UNREAD = 2;
    public static final int STORE_ON_SEND_OFF = 0;
    public static final int STORE_ON_SEND_ON = 1;
    public static final int SMLOCATION_UNSPECIFIED = 0;
    public static final int SMLOCATION_ME = 1;
    public static final int SMLOCATION_SIM = 2;
    public static final int SMLOCATION_MU_DRAFT = 3;
    public static final int SMLOCATION_MU_ARCHIVE = 4;
    public static final int SMTYPE_TEXT = 0;
    public static final int SMTYPE_BINARY = 1;
    public static final int SMTYPE_CELL = 2;
    public static final int SMTYPE_TEXT_EM = 3;
    public static final int SMTYPE_BINARY_EM = 4;
    public static final int SMTYPE_STATUS_REPORT = 5;
    public static final int SMSTATUS_UNSPECIFIED = 0;
    public static final int SMSTATUS_UNREAD = 1;
    public static final int SMSTATUS_READ = 2;
    public static final int SMSTATUS_SENT = 3;
    public static final int SMSTATUS_UNSENT = 4;
    public static final int SMDELIVERYSTATUS_OK = 0;
    public static final int SMDELIVERYSTATUS_CONGESTION = 1;
    public static final int SMDELIVERYSTATUS_MEBUSY = 2;
    public static final int SMDELIVERYSTATUS_NORESP = 3;
    public static final int SMDELIVERYSTATUS_SERVICEREJECT = 4;
    public static final int SMDELIVERYSTATUS_EXPIRED = 5;
    public static final int SMDELIVERYSTATUS_NOTOBTAINABLE = 6;
    public static final int SMDELIVERYSTATUS_NOTAVAILABLE = 7;
    public static final int SMDELIVERYSTATUS_GENERAL = 8;
    public static final short RT_READSMDETAILS = 1000;
    public static final short RT_SETSMSTATUSREAD = 1001;
    public static final short RT_SENDTEXTSM = 1002;
    public static final short RT_STORETEXTSM = 1003;
    public static final short RT_DELETESM = 1004;
    public static final short RT_DELETEALLSM = 1005;
    public static final short RT_SETCENTERNUMBER = 1006;
    public static final short RT_SETVALIDITYPERIOD = 1007;
    public static final short RT_SETDELIVERYREPORT = 1008;
    public static final short RT_SETSTORESMONSEND = 1009;
    public static final short RT_READSTATUSREPORTDETAILS = 1010;
    public static final short RP_READSMDETAILS = 2000;
    public static final short RP_SETSMSTATUSREAD = 2001;
    public static final short RP_SENDTEXTSM = 2002;
    public static final short RP_STORETEXTSM = 2003;
    public static final short RP_DELETESM = 2004;
    public static final short RP_DELETEALLSM = 2005;
    public static final short RP_SETCENTERNUMBER = 2006;
    public static final short RP_SETVALIDITYPERIOD = 2007;
    public static final short RP_SETDELIVERYREPORT = 2008;
    public static final short RP_SETSTORESMONSEND = 2009;
    public static final short RP_READSTATUSREPORTDETAILS = 2010;

    public void readSMDetails(long var1) throws DSINonFatalException, DSIFatalException;

    public void setSMStatusRead(long var1) throws DSINonFatalException, DSIFatalException;

    public void sendTextSM(String var1, String var2, int var3) throws DSINonFatalException, DSIFatalException;

    public void storeTextSM(String var1, String var2, int var3) throws DSINonFatalException, DSIFatalException;

    public void deleteSM(long var1) throws DSINonFatalException, DSIFatalException;

    public void deleteAllSM(int var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void setCenterNumber(String var1) throws DSINonFatalException, DSIFatalException;

    public void setValidityPeriod(short var1) throws DSINonFatalException, DSIFatalException;

    public void setDeliveryReport(int var1) throws DSINonFatalException, DSIFatalException;

    public void setStoreSMOnSend(int var1) throws DSINonFatalException, DSIFatalException;

    public void readStatusReportDetails(long var1) throws DSINonFatalException, DSIFatalException;
}

