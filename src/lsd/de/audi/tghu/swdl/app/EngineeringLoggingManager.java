// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.swdl.app;

import de.audi.atip.thread.ATIPThreadPool;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.model.ButtonListener;

public class EngineeringLoggingManager extends AbstractLoggingManager implements ButtonListener
{
    SWDLHistoryListHandler swdlHistoryList;
    SWDLUnusualEventListHandler swdlUnusualEventList;
    SwdlHistory currentHistory;
    SwdlUnusualEvent currentUnusualEvent;
    SwdlItem historyRoot;
    
    public EngineeringLoggingManager(final SwdlApp swdlApp) {
        super(swdlApp);
        this.swdlHistoryList = new SWDLHistoryListHandler(this, this.getHistoryList());
        this.swdlUnusualEventList = new SWDLUnusualEventListHandler(this, this.getUnusualEventList());
        this.historyRoot = new SwdlItem(null, 0, "historyRoot");
        this.swdlHistoryList.setBase(this.historyRoot);
        this.getPreConditionButton().setButtonListener(this);
        this.getPostConditionButton().setButtonListener(this);
        this.getGeneralInfoButton().setButtonListener(this);
        this.getUnusualEventsButton().setButtonListener(this);
    }
    
    private ListModelApp getHistoryList() {
        return SwdlApp.modelPool.swdlUpdateLogList;
    }
    
    private ListModelApp getUnusualEventList() {
        return SwdlApp.modelPool.swdlUnusualEventsList;
    }
    
    private LabelModelApp getLogReleaseNameLabel() {
        return SwdlApp.modelPool.swdlLogReleaseNameLabel;
    }
    
    private LabelModelApp getHistoryGeneralInfoLabel() {
        return SwdlApp.modelPool.swdlLogGeneralMessageLabel;
    }
    
    private LabelModelApp getHistoryUnusualEventLabel() {
        return SwdlApp.modelPool.swdlUnusualEventsDetailLabel;
    }
    
    private ButtonModelApp getPreConditionButton() {
        return SwdlApp.modelPool.swdlLogPreconditionButton;
    }
    
    private ButtonModelApp getPostConditionButton() {
        return SwdlApp.modelPool.swdlLogPostConditionButton;
    }
    
    private ButtonModelApp getGeneralInfoButton() {
        return SwdlApp.modelPool.swdlLogGeneralInformationButton;
    }
    
    private ButtonModelApp getUnusualEventsButton() {
        return SwdlApp.modelPool.swdlLogUnusualEventsButton;
    }
    
    public void doGetHistory() {
        SwdlApp.logHMI.log(1000000, 1114405);
        this.getLoggingDSIHandler().doGetHistory();
        if (AbstractLoggingManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(1000L);
                    EngineeringLoggingManager.this.getLoggingDSIHandler().getHistory(new String[] { "User", "User", "User" }, new int[] { 3, 3, 3 });
                }
            });
        }
    }
    
    public void updateHistory(final String[] array, final int[] array2) {
        SwdlApp.logHMI.log(1000000, 1114406, array, array2);
        this.swdlHistoryList.updateList(array, array2);
    }
    
    public void setUpdate(final int subUpdates) {
        SwdlApp.logHMI.log(1000000, 1114407, subUpdates);
        this.currentHistory.setSubUpdates(subUpdates);
        this.getLoggingDSIHandler().doGetGeneralInformation();
        if (AbstractLoggingManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(500L);
                    EngineeringLoggingManager.this.getLoggingDSIHandler().getGeneralInformation(false, "2006-12-18 16:39", "2006-12-18 16:49", false, EngineeringLoggingManager.this.currentHistory.getName(), 321343811, new int[] { 3283335, 206963, 832074392, 0, 1, 6312 }, true, 3);
                }
            });
        }
    }
    
    public void updateGeneralInformation(final boolean b, final String s, final String s2, final boolean b2, final String s3, final int n, final int[] array, final boolean b3, final int n2) {
        SwdlApp.logHMI.log(1000000, 1114408, s3, s);
        final StringBuffer sb = new StringBuffer();
        if (b) {
            sb.append(this.getI18nText(177152));
        }
        else {
            sb.append(this.getI18nText(177153));
        }
        sb.append("\n");
        sb.append(Utilities.formatMessage(this.getI18nText(177137), new String[] { s }));
        sb.append("\n");
        sb.append(Utilities.formatMessage(this.getI18nText(177138), new String[] { s2 }));
        sb.append("\n");
        if (b2) {
            sb.append(this.getI18nText(177139));
        }
        else {
            sb.append(this.getI18nText(177140));
        }
        sb.append("\n");
        sb.append(Utilities.formatMessage(this.getI18nText(177141), new String[] { s3 }));
        sb.append("\n");
        sb.append(Utilities.formatMessage(this.getI18nText(177142), new String[] { Utilities.intToHex(n) }));
        sb.append("\n");
        sb.append(Utilities.formatMessage(this.getI18nText(177143), new int[] { n2 }));
        sb.append("\n");
        if (b3) {
            sb.append(this.getI18nText(177144));
            sb.append("\n");
        }
        if (array != null && array.length > 0) {
            sb.append(Utilities.formatMessage(this.getI18nText(177145), new String[] { "" }));
            for (int i = 0; i < array.length; i += 2) {
                sb.append("\n");
                Utilities.formatHex(sb, array[i]);
                if (i + 1 < array.length) {
                    Utilities.formatHex(sb, array[i + 1]);
                }
            }
        }
        this.getHistoryGeneralInfoLabel().setText(sb.toString());
    }
    
    public void doGetUnusualEvents() {
        this.getLoggingDSIHandler().doGetUnusualEvents();
        if (AbstractLoggingManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(500L);
                    EngineeringLoggingManager.this.getLoggingDSIHandler().getUnusualEvents(new int[] { 256, 318, 333, 288, 357 }, new String[] { "18:00", "18:10", "18:20", "18:30" });
                }
            });
        }
    }
    
    public void updateUnusualEvents(final String[] array, final String[] array2) {
        SwdlApp.logHMI.log(1000000, 1114409, array, array2);
        this.swdlUnusualEventList.updateList(array2, array);
    }
    
    public void doGetUnusualEvent(final int index) {
        this.getLoggingDSIHandler().doGetUnusualEvent(index);
        if (AbstractLoggingManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                int tmpIndex = index;
                
                public void run() {
                    Utilities.sleep(500L);
                    EngineeringLoggingManager.this.getLoggingDSIHandler().getUnusualEvent(this.tmpIndex, "17:77", "AMP", "app", (byte)37, 5);
                }
            });
        }
    }
    
    public void updateUnusualEvent(final String text, final int n, final String s, final String s2, final String s3, final byte b, final int n2) {
        SwdlApp.logHMI.log(1000000, 1114410, s2, s3, n);
        this.getHistoryUnusualEventLabel().setText(text);
    }
    
    public void selectHistory(final int n) {
        this.currentHistory = (SwdlHistory)this.swdlHistoryList.getEntry(n);
        this.getLogReleaseNameLabel().setText(this.currentHistory.getName());
        this.swdlUnusualEventList.setBase(this.currentHistory);
        this.getLoggingDSIHandler().doSetUpdate(this.currentHistory.getDate() + " " + this.currentHistory.getName());
        if (AbstractLoggingManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(500L);
                    EngineeringLoggingManager.this.getLoggingDSIHandler().setUpdate(3);
                }
            });
        }
    }
    
    public void selectUnusualEvent(final int n) {
        this.currentUnusualEvent = (SwdlUnusualEvent)this.swdlUnusualEventList.getEntry(n);
        this.getLoggingDSIHandler().doGetUnusualEvent(this.currentUnusualEvent.getId());
        if (AbstractLoggingManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                int tmpIndex = EngineeringLoggingManager.this.currentUnusualEvent.getId();
                
                public void run() {
                    Utilities.sleep(500L);
                    EngineeringLoggingManager.this.getLoggingDSIHandler().getUnusualEvent(this.tmpIndex, "17:77", "AMP", "app", (byte)37, 5);
                }
            });
        }
    }
    
    public void keyPressed(final int n) {
        SwdlApp.logHMI.log(100000000, 1114290, n);
    }
    
    public void keyReleased(final int n) {
        SwdlApp.logHMI.log(100000000, 1114291, n);
    }
    
    public void keyTyped(final int n) {
        SwdlApp.logHMI.log(1000000, 1114292, n);
        switch (n) {
            case 170076: {
                this.getDeviceInfoManager().doGetDevices(3, null, true);
                this.getPreConditionButton().fireEvent(0);
                break;
            }
            case 170075: {
                this.getDeviceInfoManager().doGetDevices(4, null, true);
                this.getPostConditionButton().fireEvent(0);
                break;
            }
            case 170073: {
                this.getLoggingDSIHandler().doGetGeneralInformation();
                if (AbstractLoggingManager.SIMULATE) {
                    ATIPThreadPool.getDefault().execute(new Runnable() {
                        public void run() {
                            Utilities.sleep(500L);
                            EngineeringLoggingManager.this.getLoggingDSIHandler().getGeneralInformation(true, "2006-12-05 17:25", "2006-12-05 17:30", false, "E16A", 663115801, new int[] { -559038737, -889271554, 0, 1, 2, 3, 4 }, false, 4);
                            SwdlApp.logHMI.log(1000000, "Shutdown now!");
                        }
                    });
                }
                this.getGeneralInfoButton().fireEvent(0);
                break;
            }
            case 170078: {
                this.doGetUnusualEvents();
                this.getUnusualEventsButton().fireEvent(0);
                break;
            }
            default: {
                SwdlApp.logHMI.log(10000000, 1114293, n);
                break;
            }
        }
    }
}
