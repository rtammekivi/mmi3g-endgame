/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.sim.persistence;

import de.audi.tghu.development.model.TLVEncoder;
import java.util.Hashtable;
import java.util.Random;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.persistence.DSIPersistence;
import org.dsi.ifc.persistence.DSIPersistenceListener;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class FakePersistence
implements DSIPersistence {
    private DSIPersistenceListener listener = null;
    private static final Hashtable htSpaces = new Hashtable();
    private static final Hashtable htValues = new Hashtable();
    private ServiceTracker tracker;
    private BundleContext context;
    static int x = 0;

    class ChangeFaker
    implements Runnable {
        Random r = new Random();

        ChangeFaker() {
        }

        public void run() {
            try {
                while (true) {
                    htValues.put((Object)new Long((long)22001L), (Object)new Integer((int)(this.r.nextInt() & 0xFF)));
                    Thread.sleep((long)2000L);
                }
            }
            catch (InterruptedException interruptedException) {
                interruptedException.printStackTrace();
                return;
            }
        }
    }

    public void initialize(BundleContext bundleContext) {
        this.context = bundleContext;
        this.tracker = new ServiceTracker((BundleContext)bundleContext, (String)(org.dsi.ifc.persistence.DSIPersistenceListener.class).getName(), (ServiceTrackerCustomizer)new ServiceTrackerCustomizer(){

            public Object addingService(ServiceReference serviceReference) {
                FakePersistence.this.listener = (DSIPersistenceListener)FakePersistence.this.context.getService(serviceReference);
                return ((FakePersistence)FakePersistence.this).listener;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
                ((FakePersistence)FakePersistence.this).listener = (DSIPersistenceListener)((DSIPersistenceListener)object);
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                if (object == ((FakePersistence)FakePersistence.this).listener) {
                    ((FakePersistence)FakePersistence.this).listener = null;
                }
            }
        });
        this.tracker.open();
    }

    public void writeInt(int n, long l, int n2) throws DSINonFatalException, DSIFatalException {
        Hashtable hashtable = (Hashtable)htSpaces.get((Object)new Integer((int)n));
        if (hashtable != null) {
            if (l == 30000L) {
                this.listener.writeInt((int)n, (long)l, (int)0);
            } else if (l == 21000L) {
                x = n2;
                this.listener.writeInt((int)n, (long)l, (int)0);
            } else {
                hashtable.put((Object)new Long((long)l), (Object)new Integer((int)n2));
                this.listener.writeInt((int)n, (long)l, (int)0);
            }
        }
    }

    public void writeString(int n, long l, String string) throws DSINonFatalException, DSIFatalException {
        Hashtable hashtable = (Hashtable)htSpaces.get((Object)new Integer((int)n));
        if (hashtable != null) {
            if (l == 30000L) {
                this.listener.writeString((int)n, (long)l, (int)0);
            } else {
                hashtable.put((Object)new Long((long)l), (Object)string);
                this.listener.writeString((int)n, (long)l, (int)0);
            }
        }
    }

    public void writeArray(int n, long l, int[] nArray) throws DSINonFatalException, DSIFatalException {
        System.err.println((String)"FakePersistence.writeArray(): not implemented");
    }

    public void writeBuffer(int n, long l, byte[] byArray) throws DSINonFatalException, DSIFatalException {
        System.err.println((String)"FakePersistence.writeBuffer(): not implemented");
    }

    public void writeIntSet(int n, long l, int n2, int[] nArray) throws DSINonFatalException, DSIFatalException {
        Hashtable hashtable = (Hashtable)htSpaces.get((Object)new Integer((int)n));
        if (hashtable != null) {
            for (int i = 0; i < n2; ++i) {
                hashtable.put((Object)new Long((long)(l + (long)i)), (Object)new Integer((int)nArray[i]));
            }
        }
    }

    public void writeStringSet(int n, long l, int n2, String[] stringArray) throws DSINonFatalException, DSIFatalException {
        Hashtable hashtable = (Hashtable)htSpaces.get((Object)new Integer((int)n));
        if (hashtable != null) {
            for (int i = 0; i < n2; ++i) {
                hashtable.put((Object)new Long((long)(l + (long)i)), (Object)new String((String)stringArray[i]));
            }
        }
    }

    public void writIntArraySet(int n, long l, int n2, int[] nArray) throws DSINonFatalException, DSIFatalException {
        System.err.println((String)"FakePersistence.writeIntArraySet(): not implemented");
    }

    public void writeObjectSet(int n, long l, int n2, byte[] byArray) throws DSINonFatalException, DSIFatalException {
        System.err.println((String)"FakePersistence.writeObjectSet(): not implemented");
    }

    public void readInt(int n, long l) throws DSINonFatalException, DSIFatalException {
        Hashtable hashtable = (Hashtable)htSpaces.get((Object)new Integer((int)n));
        block: if (hashtable != null) {
            if (l == 21000L) {
                htValues.put((Object)new Long((long)21000L), (Object)new Integer((int)x));
                x = (x + 1) % 20;
                htValues.put((Object)new Long((long)22001L), (Object)new Integer((int)(50 - x)));
            }
            Object object;
            if ((object = hashtable.get((Object)new Long((long)l))) == null) {
                this.listener.readInt((int)n, (long)l, (int)-1, (int)2);
                return;
            }
            if (object instanceof Integer) {
                Integer n2 = (Integer)object;
                if (this.listener != null) {
                    this.listener.readInt((int)n, (long)l, (int)n2.intValue(), (int)0);
                }
                break block;
            }
            if (object instanceof Boolean) {
                boolean bl = ((Boolean)object).booleanValue();
                int n3 = bl == true ? 1 : 0;
                if (this.listener != null) {
                    this.listener.readInt((int)n, (long)l, (int)n3, (int)0);
                }
                break block;
            }
            this.listener.readInt((int)n, (long)l, (int)-1, (int)5);
        } else {
            this.listener.readInt((int)n, (long)l, (int)-1, (int)1);
        }
    }

    public void readString(int n, long l) throws DSINonFatalException, DSIFatalException {
        Hashtable hashtable = (Hashtable)htSpaces.get((Object)new Integer((int)n));
        Object object;
        if (hashtable != null) {
            object = hashtable.get((Object)new Long((long)l));
            if (object == null) {
                this.listener.readString((int)n, (long)l, null, (int)2);
                return;
            }
            String string;
            if (object instanceof String) {
                string = (String)object;
                if (this.listener != null) {
                    this.listener.readString((int)n, (long)l, (String)string, (int)0);
                }
            } else {
                this.listener.readString((int)n, (long)l, null, (int)5);
            }
        } else {
            this.listener.readString((int)n, (long)l, null, (int)1);
        }
    }

    public void readArray(int n, long l) throws DSINonFatalException, DSIFatalException {
        Hashtable hashtable = (Hashtable)htSpaces.get((Object)new Integer((int)n));
        Object object;
        if (hashtable != null) {
            object = hashtable.get((Object)new Long((long)l));
            if (object == null) {
                this.listener.readArray((int)n, (long)l, null, (int)2);
                return;
            }
            int[] nArray;
            if (object instanceof int[]) {
                nArray = (int[])(Object)object;
                if (this.listener != null) {
                    this.listener.readArray((int)n, (long)l, nArray, (int)0);
                }
            } else {
                this.listener.readArray((int)n, (long)l, null, (int)5);
            }
        } else {
            this.listener.readArray((int)n, (long)l, null, (int)1);
        }
    }

    public void readBuffer(int n, long l) throws DSINonFatalException, DSIFatalException {
        if (n == 234524) {
            if (l == 25001L) {
                TLVEncoder tLVEncoder = new TLVEncoder();
                tLVEncoder.encodeString((String)"Bayern 3");
                tLVEncoder.encodeSInt((int)976);
                tLVEncoder.encodeString((String)"Antenne");
                tLVEncoder.encodeSInt((int)1002);
                tLVEncoder.encodeString((String)"Galaxy");
                tLVEncoder.encodeSInt((int)1079);
                tLVEncoder.terminate();
                byte[] byArray = tLVEncoder.getResult();
                tLVEncoder = null;
                this.listener.readBuffer((int)n, (long)l, byArray, (int)0);
            } else if (l == 25002L) {
                TLVEncoder tLVEncoder = new TLVEncoder();
                tLVEncoder.encodeSByte((byte)1);
                tLVEncoder.encodeSByte((byte)1);
                tLVEncoder.encodeSByte((byte)0);
                tLVEncoder.encodeSByte((byte)1);
                tLVEncoder.encodeSByte((byte)0);
                tLVEncoder.encodeSByte((byte)1);
                tLVEncoder.encodeSByte((byte)0);
                tLVEncoder.encodeSByte((byte)0);
                tLVEncoder.encodeSByte((byte)1);
                tLVEncoder.encodeSByte((byte)0);
                tLVEncoder.encodeSByte((byte)1);
                tLVEncoder.encodeSByte((byte)0);
                tLVEncoder.encodeSByte((byte)1);
                tLVEncoder.encodeSByte((byte)0);
                tLVEncoder.encodeSByte((byte)0);
                tLVEncoder.encodeSByte((byte)1);
                tLVEncoder.encodeSByte((byte)0);
                tLVEncoder.encodeSByte((byte)1);
                tLVEncoder.encodeSByte((byte)1);
                tLVEncoder.encodeSByte((byte)0);
                tLVEncoder.encodeSByte((byte)1);
                tLVEncoder.terminate();
                byte[] byArray = tLVEncoder.getResult();
                tLVEncoder = null;
                this.listener.readBuffer((int)n, (long)l, byArray, (int)0);
            } else {
                this.listener.readBuffer((int)n, (long)l, null, (int)2);
            }
        } else {
            this.listener.readBuffer((int)n, (long)l, null, (int)1);
        }
    }

    public void readIntSet(int n, long l, int n2) throws DSINonFatalException, DSIFatalException {
        System.err.println((String)"FakePersistence.readIntSet(): not implemented");
    }

    public void readStringSet(int n, long l, int n2) throws DSINonFatalException, DSIFatalException {
        System.err.println((String)"FakePersistence.readStringSet(): not implemented");
    }

    public void readIntArraySet(int n, long l, int n2) throws DSINonFatalException, DSIFatalException {
        System.err.println((String)"FakePersistence.readIntArraySet(): not implemented");
    }

    public void readObjectSet(int n, long l, int n2) throws DSINonFatalException, DSIFatalException {
        System.err.println((String)"FakePersistence.readObjectSet(): not implemented");
    }

    public String getServiceAdapterVersion() {
        return "1.0";
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        System.err.println((String)"FakePersistence.setNotification(): not implemented");
    }

    public void setNotification(short s, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        System.err.println((String)"FakePersistence.setNotification(): not implemented");
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        System.err.println((String)"FakePersistence.setNotification(): not implemented");
    }

    public void clearNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        System.err.println((String)"FakePersistence.clearNotification(): not implemented");
    }

    public void clearNotification(short s, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        System.err.println((String)"FakePersistence.clearNotification(): not implemented");
    }

    public void clearNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        System.err.println((String)"FakePersistence.clearNotification(): not implemented");
    }

    public String getName() {
        return (org.dsi.ifc.persistence.DSIPersistence.class).getName();
    }

    public void addNotification(int n, long[] lArray) throws DSINonFatalException, DSIFatalException {
    }

    public void removeNotification(int n, long[] lArray) throws DSINonFatalException, DSIFatalException {
    }

    public void enterGreenEngineeringMenu() throws DSINonFatalException, DSIFatalException {
    }

    public void leaveGreenEngineeringMenu() throws DSINonFatalException, DSIFatalException {
    }

    public void enterEngineeringSession(int n) throws DSINonFatalException, DSIFatalException {
    }

    public void exitEngineeringSession(int n) throws DSINonFatalException, DSIFatalException {
    }

    public void flushSQLDatabase() throws DSINonFatalException, DSIFatalException {
    }

    public void getVisibleSystemLanguages() throws DSINonFatalException, DSIFatalException {
    }

    public void setSQLDatabaseMedium(int n) throws DSINonFatalException, DSIFatalException {
    }

    static {
        htValues.put((Object)new Long((long)10000L), (Object)"japan");
        htValues.put((Object)new Long((long)10001L), (Object)new Integer((int)99));
        htValues.put((Object)new Long((long)21000L), (Object)new Integer((int)53));
        htValues.put((Object)new Long((long)21001L), (Object)new Integer((int)0));
        htValues.put((Object)new Long((long)21002L), (Object)new Integer((int)20));
        htValues.put((Object)new Long((long)22000L), (Object)"German");
        htValues.put((Object)new Long((long)22001L), (Object)new Integer((int)220));
        htValues.put((Object)new Long((long)22002L), (Object)new Integer((int)14));
        htValues.put((Object)new Long((long)22003L), (Object)"MMIHighNavMedia");
        htValues.put((Object)new Long((long)24000L), (Object)new Boolean((boolean)true));
        htValues.put((Object)new Long((long)25000L), (Object)new Integer((int)7));
        htValues.put((Object)new Long((long)25001L), (Object)new Integer((int)0));
        htValues.put((Object)new Long((long)25002L), (Object)new Integer((int)20));
        htValues.put((Object)new Long((long)20016L), (Object)new Integer((int)20));
        htValues.put((Object)new Long((long)20017L), (Object)new Integer((int)0));
        htValues.put((Object)new Long((long)20018L), (Object)new Integer((int)31));
        htValues.put((Object)new Long((long)20019L), (Object)new Integer((int)3));
        htValues.put((Object)new Long((long)20020L), (Object)new Integer((int)-6));
        htValues.put((Object)new Long((long)20021L), (Object)new Integer((int)6));
        htValues.put((Object)new Long((long)20022L), (Object)new Integer((int)5));
        htValues.put((Object)new Long((long)20023L), (Object)new Integer((int)-6));
        htValues.put((Object)new Long((long)20024L), (Object)new Integer((int)6));
        htValues.put((Object)new Long((long)20151L), (Object)new Integer((int)47));
        htValues.put((Object)new Long((long)26000L), (Object)"H3_HI_EU_E6.1");
        htValues.put((Object)new Long((long)27000L), (Object)new int[]{1, 0, 0, 1, 1, 0, 1, 0, 1, 1, 1, 0, 0});
        htValues.put((Object)new Long((long)27001L), (Object)new int[]{3, 4, 5, 6});
        htSpaces.put((Object)new Integer((int)234524), (Object)htValues);
    }
}
