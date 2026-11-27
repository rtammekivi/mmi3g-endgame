/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.db;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.db.AudiUpdateFile;
import de.audi.tghu.navi.app.db.DatabaseVersionChecker;
import de.audi.tghu.navi.app.util.Util;
import de.audi.tghu.update.CustomerUpdateManager;
import java.util.List;

public class DatabaseUpdateManager
implements ButtonListener {
    private LogChannel logChannel = Navigation.getLogChannel();
    private NaviModelBank modelBank = Navigation.getModelBank();
    private DatabaseVersionChecker versionChecker = new DatabaseVersionChecker();
    private static DatabaseUpdateManager manager;
    private AudiUpdateFile updateFile;
    private boolean newNavDBPopupVisible = false;

    private DatabaseUpdateManager() {
        this.modelBank.naviNewDbFoundVersionLabel.setText("");
        this.setListeners();
    }

    private void setListeners() {
        this.modelBank.navDataTransferStartButton.setButtonListener(this);
        this.modelBank.navErrorInstallDbButton.setButtonListener(this);
        this.modelBank.naviNewDbFoundInstallButton.setButtonListener(this);
    }

    public static DatabaseUpdateManager getInstance() {
        if (manager == null) {
            manager = new DatabaseUpdateManager();
        }
        return manager;
    }

    public void checkDatabaseNodes() {
        this.logChannel.log(10000000, "DatabaseUpdateManager#checkDatabaseNodes()");
        if (Util.isBasic()) {
            ATIPThreadPool.getDefault().execute(this.versionChecker);
        }
    }

    public void databaseUpdateAvailable(List list) {
        if (list != null && list.size() > 0) {
            this.updateFile = (AudiUpdateFile)list.get(0);
            this.logChannel.log(1000000, "DatabaseUpdateManager#databaseUpdateAvailable() - NavDB %1 found for activation!", (Object)this.updateFile);
            this.modelBank.naviNewDbFoundVersionLabel.setText(this.updateFile.getDisplayVersion());
            if (!this.newNavDBPopupVisible) {
                Navigation.getInstance().showPopup(40007);
            }
        } else {
            this.logChannel.log(1000000, "DatabaseUpdateManager#databaseUpdateAvailable() - empty NavDB list [popupVisible: %1]!", this.newNavDBPopupVisible);
            if (this.newNavDBPopupVisible) {
                Navigation.getInstance().removePopup(40007);
            }
        }
    }

    public void keyPressed(int n) {
        this.logChannel.log(10000000, "DatabaseUpdateManager#keyPressed( %1 )", (long)n);
        CustomerUpdateManager customerUpdateManager = Framework.getCustomerUpdateManager();
        switch (n) {
            case 40619: {
                if (customerUpdateManager != null) {
                    boolean bl = customerUpdateManager.startNavDBCopy();
                    if (bl) {
                        customerUpdateManager.prepareJumpToCustomerUpdate();
                        Navigation.fireModelEvent(n);
                    }
                    else {
                        this.logChannel.log(100000, "DatabaseUpdateManager#keyPressed(NAV_DATA_TRANSFER_START_BUTTON) - failed to start NavDB copy!");
                    }
                }
                else {
                    this.logChannel.log(100000, "DatabaseUpdateManager#keyPressed(NAV_DATA_TRANSFER_START_BUTTON) - customerUpdateManager not available!");
                }
                break;
            }
            case 40626: {
                this.logChannel.log(1000000, "DatabaseUpdateManager#keyPressed(NAVI_NEW_DB_FOUND_INSTALL_BUTTON) - NavDB %1 found for activation!", (Object)this.updateFile);
                Navigation.fireModelEvent(n);
                break;
            }
            case 40624: {
                String string = DSIResponseContainer.getInstance().getEtcConfigBase();
                this.logChannel.log(1000000, "DatabaseUpdateManager#keyPressed(NAV_ERROR_INSTALL_DB_BUTTON) - Activate NavDB from etcConfigBase: %1!", (Object)string);
                if (customerUpdateManager != null) {
                    boolean bl = customerUpdateManager.activateNavDB(string);
                    if (bl) {
                        customerUpdateManager.prepareJumpToCustomerUpdate();
                        SysApp.getInstance().getModelBank().settingsLangInfoDirectJumpChoice.setValue(0);
                        SysApp.getInstance().getModelBank().settingsLangInfoDirectJumpChoice.setValue(1);
                        Navigation.fireModelEvent(n);
                    }
                    else {
                        this.logChannel.log(100000, "DatabaseUpdateManager#keyPressed(NAV_ERROR_INSTALL_DB_BUTTON) - failed to start NavDB activation!");
                    }
                }
                else {
                    this.logChannel.log(100000, "DatabaseUpdateManager#keyPressed(NAV_ERROR_INSTALL_DB_BUTTON) - customerUpdateManager not available!");
                }
                break;
            }
            default: {
                this.logChannel.log(10000, "DatabaseUpdateManager#keyPressed() - unknown model id: %1!", (long)n);
            }
        }
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
    }

    public void newNavDBFound(boolean bl) {
        this.newNavDBPopupVisible = bl;
    }

    public void startNavDbActivation() {
        CustomerUpdateManager customerUpdateManager = Framework.getCustomerUpdateManager();
        this.logChannel.log(1000000, "DatabaseUpdateManager#startNavDbActivation() - NavDB %1 found for activation!", (Object)this.updateFile);
        if (customerUpdateManager != null) {
            boolean bl = customerUpdateManager.activateNavDB(this.updateFile.getFilename());
            if (bl) {
                customerUpdateManager.prepareJumpToCustomerUpdate();
                SysApp.getInstance().getModelBank().settingsLangInfoDirectJumpChoice.setValue(0);
                SysApp.getInstance().getModelBank().settingsLangInfoDirectJumpChoice.setValue(1);
            } else {
                this.logChannel.log(100000, "DatabaseUpdateManager#startNavDbActivation() - failed to start NavDB activation!");
            }
        } else {
            this.logChannel.log(100000, "DatabaseUpdateManager#startNavDbActivation() - customerUpdateManager not available!");
        }
    }
}

