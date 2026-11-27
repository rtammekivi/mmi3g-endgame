/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.base.Framework;
import de.audi.tghu.swdl.app.SwdlApp;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;

public abstract class SwdlBaseDSIHandler
implements DSIListener {
    String name;
    String asyncErrorTemplate;

    SwdlBaseDSIHandler(String string) {
        this.setName(string);
    }

    private void setName(String string) {
        this.name = string;
        this.asyncErrorTemplate = string + "SwdlDeviceInfo.AsyncException( errorCode: %2, errorMsg: %1, requestType: %3 ) ocurred!";
    }

    private String getName() {
        return this.name;
    }

    abstract DSIBase getDSI();

    void setNotification(short[] sArray) {
        if (this.getDSI() != null) {
            try {
                for (int i = 0; i < sArray.length; ++i) {
                    SwdlApp.logDSI.log(1000000, 1114584, (Object)this.getName(), (long)sArray[i]);
                }
                this.getDSI().setNotification(sArray, (DSIListener)this);
            }
            catch (DSIFatalException dSIFatalException) {
                SwdlApp.logDSI.log(10000, 1114585, (Object)this.getName(), (Object)sArray, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                SwdlApp.logDSI.log(1000, 1114585, (Object)this.getName(), (Object)sArray, (Throwable)dSINonFatalException);
            }
        }
    }

    void clearNotification(short[] sArray) {
        if (this.getDSI() != null) {
            try {
                for (int i = 0; i < sArray.length; ++i) {
                    SwdlApp.logDSI.log(1000000, 1114586, (Object)this.getName(), (long)sArray[i]);
                }
                this.getDSI().clearNotification(sArray, (DSIListener)this);
            }
            catch (DSIFatalException dSIFatalException) {
                SwdlApp.logDSI.log(10000, 1114587, (Object)this.getName(), (Object)sArray, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                SwdlApp.logDSI.log(10000, 1114587, (Object)this.getName(), (Object)sArray, (Throwable)dSINonFatalException);
            }
        }
    }

    boolean checkDSI(String string) {
        if (this.getDSI() == null) {
            SwdlApp.logDSI.log(100000, 1114588, (Object)this.getName(), (Object)string);
        } else {
            SwdlApp.logDSI.log(10000000, 0x1101DD, (Object)this.getName(), (Object)string);
        }
        return this.getDSI() != null;
    }

    boolean checkDSI(String string, int n) {
        if (this.getDSI() == null) {
            SwdlApp.logDSI.log(100000, 1114590, (Object)this.getName(), (Object)string, (long)n);
        } else {
            SwdlApp.logDSI.log(10000000, 1114591, (Object)this.getName(), (Object)string, (long)n);
        }
        return this.getDSI() != null;
    }

    boolean checkDSI(String string, String string2) {
        if (this.getDSI() == null) {
            SwdlApp.logDSI.log(100000, 1114590, (Object)this.getName(), (Object)string, (Object)string2);
        } else {
            SwdlApp.logDSI.log(10000000, 1114591, (Object)this.getName(), (Object)string, (Object)string2);
        }
        return this.getDSI() != null;
    }

    void dsiNonFatalError(String string, DSINonFatalException dSINonFatalException) {
        SwdlApp.logDSI.log(10000, 0x1101E0, (Object)this.getName(), (Object)string, (Throwable)dSINonFatalException);
    }

    void dsiNonFatalError(String string, int n, DSINonFatalException dSINonFatalException) {
        SwdlApp.logDSI.log(10000, 0x1101E1, (Object)this.getName(), (Object)string, (long)n, (Throwable)dSINonFatalException);
    }

    void dsiNonFatalError(String string, String string2, DSINonFatalException dSINonFatalException) {
        SwdlApp.logDSI.log(10000, 0x1101E1, (Object)this.getName(), (Object)string, (Object)string2, (Throwable)dSINonFatalException);
    }

    void dsiFatalError(String string, DSIFatalException dSIFatalException) {
        SwdlApp.logDSI.log(1000, 0x1101E0, (Object)this.getName(), (Object)string, (Throwable)dSIFatalException);
    }

    void dsiFatalError(String string, int n, DSIFatalException dSIFatalException) {
        SwdlApp.logDSI.log(1000, 0x1101E1, (Object)this.getName(), (Object)string, (long)n, (Throwable)dSIFatalException);
    }

    void dsiFatalError(String string, String string2, DSIFatalException dSIFatalException) {
        SwdlApp.logDSI.log(1000, 0x1101E1, (Object)this.getName(), (Object)string, (Object)string2, (Throwable)dSIFatalException);
    }

    void dsiCallbackError(String string, Exception exception) {
        SwdlApp.logDSI.log(10000, 1114594, (Object)this.getName(), (Object)string, (Throwable)exception);
    }

    public void asyncException(int n, String string, int n2) {
        SwdlApp.logDSI.log(10000, this.asyncErrorTemplate, (Object)string, (long)n, (long)n2);
    }

    static String getI18nText(int n) {
        return Framework.getHMIService().getText(n);
    }
}

