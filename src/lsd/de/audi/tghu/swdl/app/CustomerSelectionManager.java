/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.swdl.CustomerUpdateModelAccess;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.tghu.swdl.app.AbstractSelectionManager;
import de.audi.tghu.swdl.app.SWDLMediumListHandler;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.SwdlItem;
import de.audi.tghu.swdl.app.SwdlMedium;
import de.audi.tghu.swdl.app.Utilities;

public class CustomerSelectionManager
extends AbstractSelectionManager {
    static final String[] EMPTYSTRINGARRAY = new String[0];
    private final CustomerUpdateModelAccess modelAccess;
    private SWDLMediumListHandler swdlSourceMediumList;
    private SWDLMediumListHandler swdlDestinationMediumList;
    private SwdlItem sourceRoot = null;
    private SwdlItem destinationRoot = null;
    private SwdlMedium sourceMedium = null;
    private SwdlMedium destinationMedium = null;
    private int destination = -1;

    public CustomerSelectionManager(SwdlApp swdlApp, CustomerUpdateModelAccess customerUpdateModelAccess) {
        super(swdlApp);
        this.modelAccess = customerUpdateModelAccess;
        SwdlApp.logHMI.log(10000000, 1114484);
        this.swdlSourceMediumList = new SWDLMediumListHandler(this, this.getSourceMediaList(), true);
        this.swdlDestinationMediumList = new SWDLMediumListHandler(this, this.getDestinationMediaList(), false);
        this.sourceRoot = new SwdlItem(null, 0, "sourceRoot");
        this.swdlSourceMediumList.setBase(this.sourceRoot);
        this.destinationRoot = new SwdlItem(null, 0, "destinationRoot");
        this.swdlDestinationMediumList.setBase(this.destinationRoot);
    }

    private ChoiceModelApp getProgressStateChoice() {
        return this.modelAccess.getProgressStateChoice();
    }

    private ChoiceModelApp getPreselectedSourceChoice() {
        return this.modelAccess.getPreselectedSourceChoice();
    }

    private ChoiceModelApp getDestinationPreSelect() {
        return this.modelAccess.getPreselectedDestinationChoice();
    }

    private ListModelApp getSourceMediaList() {
        return this.modelAccess.getSourceList();
    }

    private ListModelApp getDestinationMediaList() {
        return this.modelAccess.getDestinationList();
    }

    private LabelModelApp getSourceLabel() {
        return this.modelAccess.getSourceMediumLabel();
    }

    private ChoiceModelApp getReadingMetaInfoStateChoice() {
        return this.modelAccess.getReadingMetaInfoStateChoice();
    }

    private ButtonModelApp getStartDownloadButton() {
        return this.modelAccess.getStartDownloadButton();
    }

    private LabelModelApp getErrorLabel() {
        return this.modelAccess.getErrorLabel();
    }

    private ChoiceModelApp getReadingFinalizeInfoStateChoice() {
        return this.modelAccess.getReadingFinalizeInfoStateChoice();
    }

    public void updateSourceMediaList(int[] nArray) {
        SwdlApp.logHMI.log(1000000, 1114485, (Object)nArray);
        this.swdlSourceMediumList.updateList(nArray);
    }

    public void doSelectSourceMediumId(int n) {
        SwdlApp.logHMI.log(1000000, "CustomerSelectionManager.doSelectMedium( %1 )", (long)n);
        this.getProgressStateChoice().setValue(1);
        this.getReadingMetaInfoStateChoice().setStatus(0);
        this.getReadingMetaInfoStateChoice().setValue(0);
        super.doSelectSourceMediumId(n);
    }

    public void doSelectSourceMediumIndex(int n) {
        SwdlApp.logHMI.log(1000000, "CustomerSelectionManager.doSelectSourceMediumIndex( %1 )", (long)n);
        this.sourceMedium = (SwdlMedium)this.swdlSourceMediumList.getEntry(n);
        this.getSourceLabel().setText(this.sourceMedium.getExpandedName());
        this.doSelectSourceMediumId(this.sourceMedium.getId());
        if (AbstractSelectionManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable(){

                public void run() {
                    Utilities.sleep(2000L);
                    CustomerSelectionManager.this.getSelectionDSIHandler().setMedium(5, "/mnt/cd0/releaseinfo.txt", new String[]{"Zug1", "Zug2", "Zug3"});
                    Utilities.sleep(2000L);
                    CustomerSelectionManager.this.getSelectionDSIHandler().setMedium(1, "Alles Klar", new String[]{"Bordbuch", "Bl\u00f6dsinn"});
                    Utilities.sleep(2000L);
                    CustomerSelectionManager.this.getSelectionDSIHandler().setMedium(1, "Alles Klar", new String[]{"Bordbuch"});
                }
            });
        }
    }

    public void preSelectSourceMedium(int n) {
        SwdlApp.logHMI.log(1000000, 0x110177, (long)n);
        this.getReadingMetaInfoStateChoice().setStatus(0);
        this.getReadingMetaInfoStateChoice().setValue(0);
        this.getPreselectedSourceChoice().setValue(n);
        if (n > 0) {
            this.getSourceLabel().setText(Utilities.getMediumNameById(n));
            this.getSelectionDSIHandler().doSetSourceMedium(n);
            if (AbstractSelectionManager.SIMULATE) {
                ATIPThreadPool.getDefault().execute(new Runnable(){

                    public void run() {
                        Utilities.sleep(2000L);
                        CustomerSelectionManager.this.getSelectionDSIHandler().setMedium(5, "/mnt/cd0/releaseinfo.txt", new String[]{"Zug1", "Zug2", "Zug3"});
                        Utilities.sleep(5000L);
                        CustomerSelectionManager.this.getSelectionDSIHandler().setMedium(1, "Error", new String[]{"Zug1"});
                    }
                });
            }
        } else if (n == 0) {
            this.doGetSourceMedia();
        } else {
            SwdlApp.logHMI.log(10000, 1114488);
            this.getSwdlApp().customerUpdateDone();
        }
    }

    public void doGetDestinationMedia() {
        SwdlApp.logHMI.log(1000000, 1114489);
        this.getSelectionDSIHandler().doGetDestinationMedia();
    }

    public void updateDestinationMediaList(int[] nArray) {
        SwdlApp.logHMI.log(1000000, 1114490, (Object)nArray);
        this.swdlDestinationMediumList.updateList(nArray);
        if (this.destination > 0) {
            this.doSelectDestinationMediumId(this.destination);
        } else if (this.destination == 0) {
            this.getReadingFinalizeInfoStateChoice().setStatus(1);
            this.getReadingFinalizeInfoStateChoice().setValue(1);
            if (AbstractSelectionManager.SIMULATE) {
                ATIPThreadPool.getDefault().execute(new Runnable(){

                    public void run() {
                        CustomerSelectionManager.this.doSelectDestinationMediumIndex(0);
                    }
                });
            }
        }
    }

    public void doSelectDestinationMediumIndex(int n) {
        SwdlApp.logHMI.log(1000000, "CustomerSelectionManager.doSelectDestinationMedium( %1 )", (long)n);
        this.destinationMedium = (SwdlMedium)this.swdlDestinationMediumList.getEntry(n);
        this.doSelectDestinationMediumId(this.destinationMedium.getId());
    }

    public void doSelectDestinationMediumId(int n) {
        SwdlApp.logHMI.log(1000000, "CustomerSelectionManager.doSelectDestinationMediumId( %1 )", (long)n);
        this.getReadingMetaInfoStateChoice().setStatus(0);
        this.getReadingMetaInfoStateChoice().setValue(0);
        this.getSelectionDSIHandler().doSetDestinationMedium(n);
        if (AbstractSelectionManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable(){

                public void run() {
                    CustomerSelectionManager.this.updateDestinationMedium(1, 0L, 0L, 0L);
                }
            });
        }
    }

    public void preSelectDestinationMedium(int n) {
        SwdlApp.logHMI.log(1000000, 1114492, (long)n);
        if (n == 0) {
            this.getReadingFinalizeInfoStateChoice().setStatus(0);
            this.getReadingFinalizeInfoStateChoice().setValue(0);
        } else {
            this.getReadingFinalizeInfoStateChoice().setStatus(1);
            this.getReadingFinalizeInfoStateChoice().setValue(1);
        }
        this.getDestinationPreSelect().setValue(n);
        this.destination = n;
    }

    private void doPreSelectDestinationMedium() {
        this.doGetDestinationMedia();
    }

    public void updateDestinationMedium(int n, long l, long l2, long l3) {
        SwdlApp.logHMI.log(1000000, "updateDestinationMedium(%1)", (long)n);
        if (n == 1) {
            this.startDeviceSelection();
        } else if (n == 4) {
            SwdlApp.logHMI.log(10000, "CustomerSelectionManager: Finalize target mount not found!");
            this.selectionError(this.getI18nText(177000));
        } else if (n == 2) {
            SwdlApp.logHMI.log(10000, "CustomerSelectionManager: not enough free space on device! ( medium: %1, free: %2, needed: %3 )", l3, l, l2);
            this.selectionError(this.getI18nText(177001));
        } else {
            SwdlApp.logHMI.log(10000, "CustomerSelectionManager: Finalize target general error!");
            this.selectionError(this.getI18nText(177002));
        }
    }

    private void selectionError(String string) {
        this.getErrorLabel().setText(string);
        this.getReadingMetaInfoStateChoice().setStatus(1);
        this.getReadingMetaInfoStateChoice().setValue(-1);
    }

    public void updateReleaseList(String[] stringArray, String string, int n) {
        SwdlApp.logHMI.log(1000000, 1114493, (Object)stringArray, (Object)string, (long)n);
        if (n > 0) {
            if (stringArray.length == 1) {
                this.doSelectRelease(0);
            } else if (stringArray.length == 0) {
                SwdlApp.logHMI.log(10000, 1114494);
                this.selectionError(this.getI18nText(177116));
            } else {
                SwdlApp.logHMI.log(10000, 1114495, (long)stringArray.length);
                this.selectionError(this.getI18nText(177115));
            }
        } else {
            SwdlApp.logHMI.log(10000, 0x110180, (long)n);
            this.selectionError(this.getI18nText(177111));
        }
    }

    public void doSelectRelease(int n) {
        SwdlApp.logHMI.log(1000000, 0x110181, (long)n);
        this.getSelectionDSIHandler().doSetRelease(n);
        if (AbstractSelectionManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable(){

                public void run() {
                    Utilities.sleep(2000L);
                    CustomerSelectionManager.this.getSelectionDSIHandler().setRelease(2, "C:\\Audi3G-xxx");
                    Utilities.sleep(2000L);
                    CustomerSelectionManager.this.getSelectionDSIHandler().setRelease(1, "Ok");
                }
            });
        }
    }

    public void updateReleaseResult(String string, int n) {
        SwdlApp.logHMI.log(1000000, 1114498, (Object)string, (long)n);
        if (n > 0) {
            if (this.destination >= 0) {
                this.doPreSelectDestinationMedium();
            } else {
                this.startDeviceSelection();
            }
        } else {
            SwdlApp.logHMI.log(10000, 1114499, (long)n);
            this.selectionError(this.getI18nText(177111));
        }
    }

    private void startDeviceSelection() {
        SwdlApp.logHMI.log(1000000, "CustomerSelectionManager.startDeviceSelection()");
        this.doSetInstallationType(true);
        this.getDeviceInfoManager().doGetDevices(1, null, true);
    }

    public void updateConsistency(int n) {
        SwdlApp.logHMI.log(1000000, 1114500, (long)n);
        if (n == 1) {
            this.getSelectionDSIHandler().doGetIncompatibleDevices();
            if (AbstractSelectionManager.SIMULATE) {
                ATIPThreadPool.getDefault().execute(new Runnable(){

                    public void run() {
                        Utilities.sleep(100L);
                        CustomerSelectionManager.this.getSelectionDSIHandler().getIncompatibleDevices(new String[0], new String[0]);
                    }
                });
            }
        } else {
            SwdlApp.logHMI.log(10000000, 1114501);
            this.selectionError(this.getI18nText(177117));
        }
    }

    public void updateConsistency(int n, boolean bl, String string, int n2) {
        SwdlApp.logHMI.log(10000000, 1114502, (Object)Integer.toString(n), (Object)("" + bl), (Object)(string + " " + n2));
        if (bl) {
            this.getSelectionDSIHandler().doGetIncompatibleDevices();
            if (AbstractSelectionManager.SIMULATE) {
                ATIPThreadPool.getDefault().execute(new Runnable(){

                    public void run() {
                        Utilities.sleep(100L);
                        CustomerSelectionManager.this.getSelectionDSIHandler().getIncompatibleDevices(new String[0], new String[0]);
                    }
                });
            }
        } else {
            SwdlApp.logHMI.log(10000000, 1114501);
            this.selectionError(this.getI18nText(177117) + "\n" + string);
        }
    }

    public void updateIncompatibleDevices(String[] stringArray, String[] stringArray2) {
        SwdlApp.logHMI.log(10000000, 1114503, (Object)stringArray, (Object)stringArray2);
        if (stringArray == null || stringArray.length == 0) {
            this.getStartDownloadButton().fireEvent(0);
        } else {
            SwdlApp.logHMI.log(10000000, 0x110188);
            this.selectionError(this.getI18nText(177114));
        }
    }
}

