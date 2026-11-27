/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.log.LogChannel;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.tghu.data.exchange.PasswordStore;
import de.audi.tghu.redengineering.app.EngineeringActivator;
import de.audi.tghu.redengineering.app.ie.IEApp;
import de.audi.tghu.redengineering.app.ie.IEClient;
import de.audi.tghu.redengineering.app.ie.IEStorage;
import de.audi.tghu.redengineering.app.ie.ImportPopup;
import de.audi.tghu.redengineering.app.ie.handler.AddressbookHandler;
import de.audi.tghu.redengineering.app.ie.handler.AsiaNaviHandler;
import de.audi.tghu.redengineering.app.ie.handler.HMINaviHandler;
import de.audi.tghu.redengineering.app.ie.handler.NaviHandler;
import de.audi.tghu.redengineering.app.ie.handler.SoundHandler;
import de.audi.tghu.redengineering.app.ie.handler.SwdlSelectionHandler;
import de.audi.tghu.redengineering.app.ie.tasks.CopyTask;
import de.audi.tghu.redengineering.app.ie.tasks.ExportTask;
import de.audi.tghu.redengineering.app.ie.tasks.IETask;
import de.audi.tghu.redengineering.app.ie.tasks.ImportTask;
import de.audi.tghu.redengineering.app.ie.tasks.UnzipTask;
import de.audi.tghu.redengineering.app.ie.tasks.ZipTask;
import de.audi.tghu.swdl.app.SWDLModelBank;
import java.io.File;
import java.util.ArrayList;

public class IEApplication
implements IEApp,
ButtonListener,
ChoiceListener {
    public static IEApplication diagnoseInstance;
    final LogChannel lc = EngineeringActivator.getLogChannel("App.Engineering.IE");
    private final IEStorage storage = new IEStorage(Framework.getStorageManager(), this.lc);
    public final SoundHandler soundHandler;
    public final AddressbookHandler addressbookHandler;
    public final NaviHandler naviHandler;
    public final HMINaviHandler hmiNaviHandler = new HMINaviHandler(this.storage, this.lc);
    public final AsiaNaviHandler asiaNaviHandler;
    public final SwdlSelectionHandler swdlHandler;
    public final ImportPopup importPopup;
    public final SWDLModelBank mb;
    private final ArrayList clientList = new ArrayList();
    final PasswordStore passwordHandler = new PasswordStore(Framework.getStorageManager(), this.lc);
    private int medium = 1;
    private IETask ieTask;

    public IEApplication(SWDLModelBank sWDLModelBank) {
        diagnoseInstance = this;
        this.mb = sWDLModelBank;
        this.swdlHandler = new SwdlSelectionHandler(this);
        this.addressbookHandler = new AddressbookHandler(this.lc);
        this.naviHandler = new NaviHandler(this.lc);
        this.asiaNaviHandler = new AsiaNaviHandler(this.lc);
        this.soundHandler = new SoundHandler(this.lc);
        this.importPopup = new ImportPopup(this);
        this.mb.swdlSettingsImportButton.setButtonListener(this);
        this.mb.swdlSettingsExportButton.setButtonListener(this);
        this.mb.swdlSettingsUsbImportChoice.setChoiceListener(this);
        this.mb.swdlSettingsSdCardImportChoice.setChoiceListener(this);
        this.mb.swdlImportProgressChoice.setStatus(0);
    }

    void addClient(IEClient iEClient) {
        this.lc.log(10000000, 1114165, (Object)iEClient);
        this.clientList.add(iEClient);
    }

    void removeClient(IEClient iEClient) {
        this.lc.log(10000000, 1114166, (Object)iEClient);
        this.clientList.remove(iEClient);
    }

    void delete(File file) {
        if (file.exists()) {
            this.lc.log(10000000, "IEApplication.delete( %1 )", (Object)file);
            boolean bl = file.delete();
            if (!bl) {
                this.lc.log(10000, "IEApplication.delete( %1 ) failed!", (Object)file);
            }
        }
    }

    public LogChannel getLogChannel() {
        return this.lc;
    }

    public SWDLModelBank getModelBank() {
        return this.mb;
    }

    public void updateProgressbar() {
        this.lc.log(10000000, 1114169);
    }

    public void exportFinished(boolean bl) {
        this.lc.log(10000000, 1114170, bl);
        if (bl) {
            this.logProgress("next step of export --> zip exported files");
            ZipTask zipTask = new ZipTask(this);
            ATIPThreadPool.getDefault().execute(zipTask);
        } else {
            this.showResultScreen(false, "export failed");
        }
    }

    public void importFinished(boolean bl) {
        this.lc.log(10000000, 1114171, bl);
        if (bl) {
            this.showResultScreen(true, "import finished successfull");
        } else {
            this.showResultScreen(false, "import failed");
        }
        this.importPopup.importFinished(bl);
    }

    public void unzipFinished(boolean bl) {
        this.lc.log(10000000, 1114172, bl);
        if (bl) {
            this.logProgress("next step of import --> trigger import of each client");
            this.ieTask.start();
        } else {
            this.showResultScreen(false, "unzipping failed  --> import failed");
        }
    }

    public void zipFinished(boolean bl) {
        this.lc.log(10000000, 1114173, bl);
        if (bl) {
            this.logProgress("next step of export --> encrypt zip file");
            this.swdlHandler.encrypt(IEClient.IE_ZIPFILE, this.passwordHandler.getPassword());
        } else {
            this.showResultScreen(false, "zipping failed --> export failed");
        }
    }

    public void decryptionFinished(boolean bl) {
        this.lc.log(10000000, 1114174, bl);
        if (bl) {
            this.logProgress("next step of import --> unzip decrypted file");
            UnzipTask unzipTask = new UnzipTask(this);
            ATIPThreadPool.getDefault().execute(unzipTask);
        } else {
            this.showResultScreen(false, "decryption failed --> import failed");
        }
    }

    public void encryptionFinished(boolean bl) {
        this.lc.log(10000000, 1114175, bl);
        if (bl) {
            File file = this.getMedium();
            if (file != null) {
                this.logProgress("next setp of export --> copy to USB/SD");
                CopyTask copyTask = new CopyTask(this, IEClient.IE_ZIPFILE_AES, file);
                ATIPThreadPool.getDefault().execute(copyTask);
            } else {
                this.showResultScreen(false, "No medium (USB, SD) found --> export failed");
            }
        } else {
            this.showResultScreen(false, "encryption failed --> export failed");
        }
    }

    public void copyFinished(boolean bl) {
        this.lc.log(10000000, 0x110040, bl);
        if (this.isExportRunning()) {
            if (bl) {
                this.showResultScreen(true, "export finished successfull");
            } else {
                this.showResultScreen(false, "copy failed  --> export failed");
            }
        } else if (bl) {
            this.showResultScreen(true, "copy finished successfull (end of import)");
        } else {
            this.showResultScreen(false, "copy failed --> import failed");
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        switch (n) {
            case 170130: {
                this.lc.log(10000000, 0x110041);
                this.medium = 0;
                break;
            }
            case 170128: {
                this.lc.log(10000000, 1114178);
                this.medium = 1;
                break;
            }
            default: {
                this.lc.log(10000, 1114179, (long)n);
                return;
            }
        }
        this.mb.swdlSettingsResultChoice.setStatus(0);
        this.mb.swdlSettingsUsbImportChoice.fireEvent(0);
        if (this.isExportRunning()) {
            this.ieTask.start();
        } else {
            File file = this.getMedium();
            if (file != null) {
                File file2 = new File(file, "ie.zip.aes");
                CopyTask copyTask = new CopyTask(this, file2, IEClient.EXCHANGE_DIR);
                ATIPThreadPool.getDefault().execute(copyTask);
            } else {
                this.showResultScreen(false, "No medium (USB, SD) found --> import not possible");
            }
        }
    }

    public void keyTyped(int n) {
        switch (n) {
            case 170125: {
                this.lc.log(10000000, 0x110044);
                this.activateImportTask();
                this.mb.swdlSettingsImportButton.fireEvent(0);
                break;
            }
            case 170124: {
                this.lc.log(10000000, 1114181);
                this.activateExportTask();
                this.mb.swdlSettingsExportButton.fireEvent(0);
                break;
            }
            default: {
                this.lc.log(10000, 1114182, (long)n);
            }
        }
    }

    public void runUserImport(String string) {
        this.lc.log(10000000, 1114183, (Object)string);
        this.activateImportTask();
        this.swdlHandler.decrypt(IEClient.IE_ZIPFILE_AES, string);
    }

    private void showResultScreen(final boolean b, final String s) {
        final int n = b ? 1000000 : 10000;
        this.lc.log(n, 1114184, s);
        int value;
        if (this.mb.swdlSettingsTypeChoice.getValue() == 0) {
            value = (b ? 0 : 2);
            this.lc.log(n, "IEApplication.showResultScreen() IMPORT --> delete temporary files");
            this.delete(IEClient.IE_ZIPFILE);
        }
        else {
            value = (b ? 1 : 3);
            this.lc.log(n, "IEApplication.showResultScreen() EXPORT --> delete temporary files");
            this.delete(IEClient.IE_ZIPFILE);
            this.delete(IEClient.IE_ZIPFILE_AES);
            this.delete(IEClient.IE_FILE_ADDRESSBOOK);
            this.delete(IEClient.IE_FILE_AUDIO);
            this.delete(IEClient.IE_FILE_NAVI_ASIA);
            this.delete(IEClient.IE_FILE_NAVI_HB);
            this.delete(IEClient.IE_FILE_NAVI_HMI);
        }
        this.mb.swdlSettingsResultChoice.setValue(value);
        this.mb.swdlSettingsResultChoice.setStatus(1);
    }

    private void logProgress(String string) {
        this.lc.log(10000000, 1114185, (Object)string);
    }

    private void activateExportTask() {
        this.ieTask = new ExportTask(this, this.clientList.listIterator());
        this.mb.swdlSettingsTypeChoice.setValue(1);
    }

    private void activateImportTask() {
        this.ieTask = new ImportTask(this, this.clientList.listIterator());
        this.mb.swdlSettingsTypeChoice.setValue(0);
    }

    private File getMedium() {
        String string = this.medium == 1 ? "sdcard" : "umass";
        this.lc.log(10000000, 1114186, (Object)IEApp.MNT_POINT, (Object)string);
        File[] fileArray = IEApp.MNT_POINT.listFiles();
        if (fileArray == null) {
            this.lc.log(10000, 1114187, (Object)IEApp.MNT_POINT);
            return null;
        }
        for (int i = 0; i < fileArray.length; ++i) {
            File file = fileArray[i];
            if (file.getName().startsWith(string)) {
                if (!file.isDirectory()) {
                    this.lc.log(100000, 1114188, (Object)file);
                    continue;
                }
                if (!file.canWrite()) {
                    this.lc.log(100000, 1114189, (Object)file);
                    continue;
                }
                this.lc.log(10000000, 1114190, (Object)file);
                return file;
            }
        }
        this.lc.log(10000, 1114191, (Object)string, (Object)IEApp.MNT_POINT);
        return null;
    }

    private boolean isExportRunning() {
        return this.mb.swdlSettingsTypeChoice.getValue() == 1;
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }
}

