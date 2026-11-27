// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.swdl.app;

import de.audi.atip.thread.ATIPThreadPool;

public class LanguageSelectionManager extends AbstractSelectionManager
{
    public LanguageSelectionManager(final SwdlApp swdlApp) {
        super(swdlApp);
    }
    
    public void updateSourceMediaList(final int[] array) {
        SwdlApp.logHMI.log(1000000, 1114531, array);
        for (int i = 0; i < array.length; ++i) {
            if (array[i] == 2) {
                SwdlApp.logHMI.log(1000000, 1114532);
                this.doSelectSourceMediumId(2);
                return;
            }
        }
        SwdlApp.logHMI.log(10000, 1114533);
        this.getSwdlApp().doneLanguageChange(1, false);
    }
    
    public void doSelectSourceMediumId(final int n) {
        SwdlApp.logHMI.log(1000000, "LanguageSelectionManager.doSelectMedium( %1 )", n);
        this.getSelectionDSIHandler().doSetSourceMedium(n);
        if (AbstractSelectionManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(2000L);
                    LanguageSelectionManager.this.getSelectionDSIHandler().setMedium(1, "--", new String[] { "LanguageDisk" });
                }
            });
        }
    }
    
    public void doSelectSourceMediumIndex(final int n) {
        SwdlApp.logHMI.log(1000000, "LanguageSelectionManager.doSelectMediumIndex( %1 )", n);
    }
    
    public void updateReleaseList(final String[] array, final String s, final int n) {
        SwdlApp.logHMI.log(1000000, 1114535, array, s, n);
        if (n > 0) {
            if (array.length == 1) {
                this.doSelectRelease(0);
            }
            else if (array.length == 0) {
                SwdlApp.logHMI.log(10000, 1114536);
                this.getSwdlApp().doneLanguageChange(2, false);
            }
            else {
                SwdlApp.logHMI.log(10000, 1114537, array.length);
                this.getSwdlApp().doneLanguageChange(2, false);
            }
        }
        else {
            SwdlApp.logHMI.log(10000, 1114538, n);
            this.getSwdlApp().doneLanguageChange(2, false);
        }
    }
    
    public void doSelectRelease(final int n) {
        SwdlApp.logHMI.log(1000000, 1114539, n);
        this.getSelectionDSIHandler().doSetRelease(n);
        if (AbstractSelectionManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(2000L);
                    LanguageSelectionManager.this.getSelectionDSIHandler().setRelease(1, "Ok");
                }
            });
        }
    }
    
    public void updateReleaseResult(final String s, final int n) {
        SwdlApp.logHMI.log(1000000, 1114540, s, n);
        if (n > 0) {
            this.doSetInstallationType(true);
            this.getDeviceInfoManager().doGetDevices(1, null, true);
        }
        else {
            SwdlApp.logHMI.log(10000, 1114541, n);
            this.getSwdlApp().doneLanguageChange(2, false);
        }
    }
    
    public void updateConsistency(final int n) {
        SwdlApp.logHMI.log(1000000, 1114500, n);
        if (n == 1) {
            this.getSelectionDSIHandler().doGetIncompatibleDevices();
            if (AbstractSelectionManager.SIMULATE) {
                ATIPThreadPool.getDefault().execute(new Runnable() {
                    public void run() {
                        Utilities.sleep(100L);
                        LanguageSelectionManager.this.getSelectionDSIHandler().getIncompatibleDevices(new String[0], new String[0]);
                    }
                });
            }
        }
        else {
            SwdlApp.logHMI.log(10000000, 1114501);
            this.getSwdlApp().doneLanguageChange(7, false);
        }
    }
    
    public void updateConsistency(final int n, final boolean b, final String s, final int n2) {
        SwdlApp.logDSI.log(10000000, 1114502, Integer.toString(n), "" + b, s + " " + n2);
        if (b) {
            this.getSelectionDSIHandler().doGetIncompatibleDevices();
            if (AbstractSelectionManager.SIMULATE) {
                ATIPThreadPool.getDefault().execute(new Runnable() {
                    public void run() {
                        Utilities.sleep(100L);
                        LanguageSelectionManager.this.getSelectionDSIHandler().getIncompatibleDevices(new String[0], new String[0]);
                    }
                });
            }
        }
        else {
            SwdlApp.logHMI.log(10000000, 1114501);
            this.getSwdlApp().doneLanguageChange(7, false);
        }
    }
    
    public void updateIncompatibleDevices(final String[] array, final String[] array2) {
        if (array == null || array.length == 0) {
            this.getProgressDSIHandler().startPanelNotification();
            this.getSelectionDSIHandler().startDownload();
            this.getProgressManager().swdlProgressEntered();
        }
        else {
            SwdlApp.logHMI.log(10000000, 1114504);
            this.getSwdlApp().doneLanguageChange(7, false);
        }
    }
}
