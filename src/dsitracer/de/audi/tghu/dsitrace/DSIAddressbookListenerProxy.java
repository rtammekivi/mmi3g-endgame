/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.addressbook.ADBDataSet
 *  org.dsi.ifc.addressbook.ADBEntry
 *  org.dsi.ifc.addressbook.ADBResolvedNumber
 *  org.dsi.ifc.addressbook.DSIAddressbookListener
 *  org.dsi.ifc.base.DSIListener
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_addressbook;
import java.util.Dictionary;
import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBResolvedNumber;
import org.dsi.ifc.addressbook.DSIAddressbookListener;
import org.dsi.ifc.base.DSIListener;

public final class DSIAddressbookListenerProxy
extends AbstractListenerTraceProxy
implements DSIAddressbookListener {

    public DSIAddressbookListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.addressbook.DSIAddressbookListener.class.getName());
    }

    public DSIAddressbookListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.addressbook.DSIAddressbookListener.class.getName());
    }

    public void updateNewEntryAvailable(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateNewEntryAvailable");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).updateNewEntryAvailable(bl, n);
    }

    public void updateViewSize(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateViewSize");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).updateViewSize(n, n2);
    }

    public void updateViewSize2nd(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateViewSize2nd");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).updateViewSize2nd(n, n2);
    }

    public void updateNewTopDestinationEntryAvailable(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateNewTopDestinationEntryAvailable");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).updateNewTopDestinationEntryAvailable(bl, n);
    }

    public void updateAdbState(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAdbState");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).updateAdbState(n, n2);
    }

    public void insertEntryResult(int n, ADBEntry aDBEntry) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "insertEntryResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_addressbook.packADBEntry(buffer, aDBEntry);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).insertEntryResult(n, aDBEntry);
    }

    public void getEntryResult(int n, ADBEntry aDBEntry) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getEntryResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_addressbook.packADBEntry(buffer, aDBEntry);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).getEntryResult(n, aDBEntry);
    }

    public void updateEntryResult(int n, ADBEntry aDBEntry) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateEntryResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_addressbook.packADBEntry(buffer, aDBEntry);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).updateEntryResult(n, aDBEntry);
    }

    public void deleteEntryResult(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "deleteEntryResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).deleteEntryResult(n);
    }

    public void deleteAllResult(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "deleteAllResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).deleteAllResult(n);
    }

    public void viewResult(int n, ADBDataSet[] aDBDataSetArray) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "viewResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_addressbook.packADBDataSetArray(buffer, aDBDataSetArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).viewResult(n, aDBDataSetArray);
    }

    public void invalidData(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "invalidData");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).invalidData(n);
    }

    public void spellerResult(int n, ADBDataSet[] aDBDataSetArray, long l, String string, String string2, boolean bl) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "spellerResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_addressbook.packADBDataSetArray(buffer, aDBDataSetArray);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).spellerResult(n, aDBDataSetArray, l, string, string2, bl);
    }

    public void getAllVoiceTagsResult(int n, long[] lArray) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getAllVoiceTagsResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLongArray(buffer, lArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).getAllVoiceTagsResult(n, lArray);
    }

    public void deleteVoiceTagsResult(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "deleteVoiceTagsResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).deleteVoiceTagsResult(n);
    }

    public void lockTEFResult(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "lockTEFResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).lockTEFResult(n);
    }

    public void getEntriesOfListResult(int n, ADBDataSet[] aDBDataSetArray) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getEntriesOfListResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_addressbook.packADBDataSetArray(buffer, aDBDataSetArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).getEntriesOfListResult(n, aDBDataSetArray);
    }

    public void resolvePhoneNumbersResult(ADBResolvedNumber[] aDBResolvedNumberArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "resolvePhoneNumbersResult");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_addressbook.packADBResolvedNumberArray(buffer, aDBResolvedNumberArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).resolvePhoneNumbersResult(aDBResolvedNumberArray, n);
    }

    public void viewResult2nd(int n, ADBDataSet[] aDBDataSetArray) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "viewResult2nd");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_addressbook.packADBDataSetArray(buffer, aDBDataSetArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).viewResult2nd(n, aDBDataSetArray);
    }

    public void spellerResult2nd(int n, ADBDataSet[] aDBDataSetArray, long l, String string, String string2, boolean bl) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "spellerResult2nd");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_addressbook.packADBDataSetArray(buffer, aDBDataSetArray);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).spellerResult2nd(n, aDBDataSetArray, l, string, string2, bl);
    }

    public void deleteCustomerDataResult(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "deleteCustomerDataResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).deleteCustomerDataResult(n);
    }

    public void resetToFactorySettingsResult(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "resetToFactorySettingsResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).resetToFactorySettingsResult(n);
    }

    public void setSortOrderResult(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setSortOrderResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).setSortOrderResult(n);
    }

    public void createBackupFileResult(String string, boolean bl) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "createBackupFileResult");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).createBackupFileResult(string, bl);
    }

    public void importBackupFileResult(String string, boolean bl) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "importBackupFileResult");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).importBackupFileResult(string, bl);
    }

    public void getListOfEntryIDsResult(long[] lArray) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getListOfEntryIDsResult");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLongArray(buffer, lArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).getListOfEntryIDsResult(lArray);
    }

    public void getEntireEntriesOfListResult(ADBEntry[] aDBEntryArray) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getEntireEntriesOfListResult");
                if (n == 2) {
                    buffer.append("|");
                    Transport_addressbook.packADBEntryArray(buffer, aDBEntryArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).getEntireEntriesOfListResult(aDBEntryArray);
    }

    public void deleteAllOppResult(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "deleteAllOppResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAddressbookListener)this.yyDestService).deleteAllOppResult(n);
    }

}

