// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.phone.app.sms;

import org.dsi.ifc.sms.SMStatusReportData;
import org.dsi.ifc.sms.SMData;
import org.dsi.ifc.sms.SMDateTime;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import java.util.TimerTask;
import java.util.Timer;
import org.dsi.ifc.sms.DSISMS;
import de.audi.tghu.phone.app.sms.SMSListener;

public class SMSSimulation implements DSISMS
{
    private static final int TIMER_VALUE = 1000;
    private SMSListener listener;
    
    public SMSSimulation(final SMSListener listener) {
        this.listener = listener;
    }
    
    public void deleteAllSM(int n, int n2) throws DSINonFatalException, DSIFatalException {
        Timer timer = new Timer();
        timer.schedule((TimerTask)new DeleteAllTask(), 1000L);
    }
    
    public void deleteSM(long l) throws DSINonFatalException, DSIFatalException {
        Timer timer = new Timer();
        timer.schedule((TimerTask)new DeletionTask(), 1000L);
    }
    
    public void readSMDetails(long l) throws DSINonFatalException, DSIFatalException {
        Timer timer = new Timer();
        timer.schedule((TimerTask)new ReadDetailsTask(), 1000L);
    }
    
    public void sendTextSM(String string, String string2, int n) throws DSINonFatalException, DSIFatalException {
        Timer timer = new Timer();
        timer.schedule((TimerTask)new SendTextTask(), 1000L);
    }
    
    public void setCenterNumber(final String s) throws DSINonFatalException, DSIFatalException {
    }
    
    public void setDeliveryReport(final int n) throws DSINonFatalException, DSIFatalException {
    }
    
    public void setSMStatusRead(final long n) throws DSINonFatalException, DSIFatalException {
    }
    
    public void setStoreSMOnSend(final int n) throws DSINonFatalException, DSIFatalException {
    }
    
    public void setValidityPeriod(final short n) throws DSINonFatalException, DSIFatalException {
    }
    
    public void storeTextSM(final String s, final String s2, final int n) throws DSINonFatalException, DSIFatalException {
    }
    
    public void clearNotification(final DSIListener dsiListener) throws DSIFatalException, DSINonFatalException {
    }
    
    public void clearNotification(final short[] array, final DSIListener dsiListener) throws DSIFatalException, DSINonFatalException {
    }
    
    public void clearNotification(final short n, final DSIListener dsiListener) throws DSIFatalException, DSINonFatalException {
    }
    
    public String getName() {
        return null;
    }
    
    public String getServiceAdapterVersion() {
        return null;
    }
    
    public void setNotification(final DSIListener dsiListener) throws DSIFatalException, DSINonFatalException {
    }
    
    public void setNotification(final short[] array, final DSIListener dsiListener) throws DSIFatalException, DSINonFatalException {
    }
    
    public void setNotification(final short n, final DSIListener dsiListener) throws DSIFatalException, DSINonFatalException {
    }
    
    public void readStatusReportDetails(long l) throws DSINonFatalException, DSIFatalException {
        Timer timer = new Timer();
        timer.schedule((TimerTask)new ReadStatusReportDetailsTask(), 1000L);
    }
    
    class DeletionTask extends TimerTask
    {
        public void run() {
            SMSSimulation.this.listener.deleteSM(1);
        }
    }
    
    class DeleteAllTask extends TimerTask
    {
        public void run() {
            SMSSimulation.this.listener.deleteAllSM(1);
        }
    }
    
    class SendTextTask extends TimerTask
    {
        public void run() {
            SMSSimulation.this.listener.sendTextSM(0);
        }
    }
    
    class ReadStatusReportDetailsTask extends TimerTask
    {
        public void run() {
            SMSSimulation.this.listener.readStatusReportDetails(0, new SMStatusReportData(1, "66688844848", "match_name_dkdkdk", 2, 0, new SMDateTime((short)2007, (short)14, (short)28, (short)7, (short)11, (short)4), new SMDateTime((short)2007, (short)12, (short)30, (short)5, (short)12, (short)5)));
        }
    }
    
    class ReadDetailsTask extends TimerTask
    {
        public void run() {
            SMSSimulation.this.listener.readSMDetails(0, new SMData(1, "110", "name", 2, 1, "Test f\u00fcr das Extrahieren der Nummern +4984199369537 und 084199369538", new SMDateTime((short)2007, (short)12, (short)30, (short)5, (short)12, (short)5), (short)0, (short)0, (short)0));
        }
    }
}
