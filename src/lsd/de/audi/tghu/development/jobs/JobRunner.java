// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.jobs;

import java.util.Map;
import java.lang.reflect.Method;
import java.lang.reflect.Modifier;
import java.util.Enumeration;
import java.lang.ref.WeakReference;
import java.util.Iterator;
import java.io.File;
import de.audi.tghu.development.util.FileUtils;
import de.audi.tghu.development.util.IErrorTypeDelegate;
import java.util.Vector;
import java.util.Hashtable;
import de.audi.tghu.development.jobs.DefaultLogger;
import de.audi.tghu.development.jobs.IJobLogger;
import de.audi.tghu.development.jobs.Job;
import de.audi.tghu.development.jobs.JobConfigurationException;
import de.audi.tghu.development.jobs.JobDefinition;
import de.audi.tghu.development.jobs.JobEvent;
import de.audi.tghu.development.jobs.JobListener;
import de.audi.tghu.development.jobs.JobManifestScanJob;
import de.audi.tghu.development.jobs.TelnetLogger;

public class JobRunner
{
    private JobTypeTable jobTypeTable;
    private Hashtable jobClassDefinitions;
    private boolean rebuildJobClassDefinitions;
    private Hashtable createdJobs;
    private Vector listeners;
    private boolean loggingMessage;
    static final IErrorTypeDelegate ERROR_DELEGATOR;
    static final FileUtils FILE_UTILS;
    private File baseDir;
    private Hashtable userProperties;
    private JobManifestScanJob scanJob;
    private static IJobLogger LOGGER_INSTANCE;
    
    public JobRunner() {
        this(null);
    }
    
    public JobRunner(final JobListener jobListener) {
        this.jobClassDefinitions = new Hashtable();
        this.rebuildJobClassDefinitions = true;
        this.createdJobs = new Hashtable();
        this.listeners = new Vector();
        this.loggingMessage = false;
        this.userProperties = new Hashtable();
        this.scanJob = null;
        this.jobTypeTable = new JobTypeTable(this);
        if (jobListener != null) {
            this.listeners.addElement(jobListener);
        }
        this.initBuildInJobs();
    }
    
    protected void initBuildInJobs() {
    }
    
    public synchronized boolean scan(String string, String string2, String string3) {
        this.baseDir = null;
        this.userProperties.clear();
        this.removeAllJobDefinitions();
        this.initBuildInJobs();
        if (this.scanJob == null) {
            this.scanJob = new JobManifestScanJob();
            this.scanJob.setRunner(this);
            this.scanJob.setJobName("jobScan");
        }
        try {
            this.scanJob.setScanDir(string);
            this.scanJob.setSearchPattern(string2);
            this.scanJob.setManifestName(string3);
            this.scanJob.execute();
            File file = this.scanJob.getManifestFile();
            if (file != null) {
                this.log("Jobmanifest: " + file);
                return true;
            }
        }
        catch (JobConfigurationException jobConfigurationException) {
            this.log(this.scanJob, jobConfigurationException.toString(), 1);
        }
        catch (Exception exception) {
            exception.printStackTrace();
        }
        this.log(this.scanJob, "Finished unsuccessful - ignored", 1);
        return false;
    }
    
    protected void setBasedir(final String s) throws JobConfigurationException {
        this.setBaseDir(new File(s));
    }
    
    protected void setBaseDir(File file) throws JobConfigurationException {
        if (!(file = FILE_UTILS.normalize(file.getAbsolutePath())).exists()) {
            throw new JobConfigurationException("Basedir " + file.getAbsolutePath() + " does not exist");
        }
        if (!file.isDirectory()) {
            throw new JobConfigurationException("Basedir " + file.getAbsolutePath() + " is not a directory");
        }
        this.baseDir = file;
        this.setUserProperty("basedir", this.baseDir.getPath());
        String string = "Job base dir set to: " + this.baseDir;
        this.log(string, 3);
    }
    
    public File getBaseDir() {
        if (this.baseDir == null) {
            try {
                this.setBasedir(".");
            }
            catch (final JobConfigurationException ex) {
                ex.printStackTrace();
            }
        }
        return this.baseDir;
    }
    
    public synchronized void addJobListener(final JobListener jobListener) {
        final Vector jobListeners = this.getJobListeners();
        jobListeners.addElement(jobListener);
        this.listeners = jobListeners;
    }
    
    public synchronized void removeJobListener(final JobListener jobListener) {
        final Vector jobListeners = this.getJobListeners();
        jobListeners.removeElement(jobListener);
        this.listeners = jobListeners;
    }
    
    public Vector getJobListeners() {
        return (Vector)this.listeners.clone();
    }
    
    public void fireJobStarted(final Job job) {
        final JobEvent jobEvent = new JobEvent(job);
        final Iterator iterator = this.listeners.iterator();
        while (iterator.hasNext()) {
            JobListener jobListener2;
            (jobListener2 = (JobListener)iterator.next()).jobStarted(jobEvent);
        }
    }
    
    public void fireJobFinished(final Job job, final Throwable exception) {
        final JobEvent jobEvent = new JobEvent(job);
        jobEvent.setException(exception);
        final Iterator iterator = this.listeners.iterator();
        while (iterator.hasNext()) {
            JobListener jobListener1;
            (jobListener1 = (JobListener)iterator.next()).jobFinished(jobEvent);
        }
    }
    
    protected void fireMessageLogged(Job job, String string, int n) {
        JobEvent jobEvent = new JobEvent(job);
        this.fireMessageLoggedEvent(jobEvent, string, n);
    }
    
    protected void fireMessageLogged(String string, int n) {
        JobEvent jobEvent = new JobEvent(this);
        this.fireMessageLoggedEvent(jobEvent, string, n);
    }
    
    private void fireMessageLoggedEvent(JobEvent jobEvent, String string, int n) {
        if (string.endsWith(IJobLogger.LINE_SEP)) {
            int n2 = string.length() - IJobLogger.LINE_SEP.length();
            jobEvent.setMessage(string.substring(0, n2), n);
        } else {
            jobEvent.setMessage(string, n);
        }
        synchronized (this) {
            if (this.loggingMessage) {
                return;
            }
            try {
                this.loggingMessage = true;
                Iterator iterator = this.listeners.iterator();
                while (iterator.hasNext()) {
                    JobListener jobListener = (JobListener)iterator.next();
                    jobListener.messageLogged(jobEvent);
                }
            }
            finally {
                this.loggingMessage = false;
            }
        }
    }
    
    public void log(final String s) {
        this.log(s, 2);
    }
    
    public void log(final String s, final int n) {
        this.fireMessageLogged(s, n);
    }
    
    public void log(final Job job, final String s, final int n) {
        this.fireMessageLogged(job, s, n);
    }
    
    public Hashtable getJobDefinitions() {
        synchronized (this.jobClassDefinitions) {
            synchronized (this.jobTypeTable) {
                if (this.rebuildJobClassDefinitions) {
                    this.jobClassDefinitions.clear();
                    final Iterator iterator = this.jobTypeTable.keySet().iterator();
                    String s;
                    Class jobClass;
                    while (iterator.hasNext()) {
                        s = (String)iterator.next();
                        jobClass = this.jobTypeTable.getJobClass(s);
                        if (jobClass == null) {
                            continue;
                        }
                        if (Job.class.isAssignableFrom(jobClass)) {
                            this.jobClassDefinitions.put(s, this.jobTypeTable.getJobClass(s));
                        }
                    }
                    this.rebuildJobClassDefinitions = false;
                }
            }
        }
        return this.jobClassDefinitions;
    }
    
    public Job createJob(final String s) throws JobConfigurationException {
        final Job newJob = this.createNewJob(s);
        if (newJob != null) {
            this.addCreatedJob(s, newJob);
        }
        return newJob;
    }
    
    private Job createNewJob(final String jobName) throws JobConfigurationException {
        final Class componentClass = this.getComponentClass(jobName);
        if (componentClass == null || !Job.class.isAssignableFrom(componentClass)) {
            return null;
        }
        final Job job = (Job)this.createComponent(jobName);
        if (job == null) {
            return null;
        }
        job.setJobName(jobName);
        this.log("   +Job: " + jobName, 4);
        return job;
    }
    
    public Class getComponentClass(final String s) {
        final JobDefinition definition = this.getDefinition(s);
        return (definition == null) ? null : definition.getJobClass(this);
    }
    
    public JobDefinition getDefinition(final String s) {
        return this.jobTypeTable.getDefinition(s);
    }
    
    public Object createComponent(final String s) {
        final JobDefinition definition = this.getDefinition(s);
        return (definition == null) ? null : definition.create(this);
    }
    
    public void addJobDefinition(final String name, final Class class1) throws JobConfigurationException {
        this.checkJobClass(class1);
        final JobDefinition jobDefinition = new JobDefinition();
        jobDefinition.setName(name);
        jobDefinition.setClassLoader(class1.getClassLoader());
        jobDefinition.setClass(class1);
        jobDefinition.setClassName(class1.getName());
        this.updateJobDefinition(jobDefinition);
    }
    
    private void updateJobDefinition(final JobDefinition jobDefinition) {
        final String name = jobDefinition.getName();
        synchronized (this.jobTypeTable) {
            this.rebuildJobClassDefinitions = true;
            final JobDefinition definition = this.jobTypeTable.getDefinition(name);
            if (definition != null) {
                if (this.sameDefinition(jobDefinition, definition)) {
                    return;
                }
                this.log("Trying to override old definition of job " + name, jobDefinition.similarDefinition(definition, this) ? 3 : 1);
                this.invalidateCreatedJobs(name);
            }
            this.log("   +Job: " + name + " " + jobDefinition.getClassName(), 4);
            this.jobTypeTable.put(name, jobDefinition);
        }
    }
    
    private void removeAllJobDefinitions() {
        synchronized (this.jobTypeTable) {
            this.rebuildJobClassDefinitions = true;
            this.invalidateAllCreatedJobs();
            this.log("Clear all job definitions", 4);
            this.jobTypeTable.clear();
        }
    }
    
    private void addCreatedJob(final String s, final Job job) {
        synchronized (this.createdJobs) {
            Vector vector = (Vector)this.createdJobs.get(s);
            if (vector == null) {
                vector = new Vector();
                this.createdJobs.put(s, vector);
            }
            vector.addElement(new WeakReference(job));
        }
    }
    
    private void invalidateCreatedJobs(final String s) {
        synchronized (this.createdJobs) {
            final Vector vector = (Vector)this.createdJobs.get(s);
            if (vector != null) {
                final Enumeration elements = vector.elements();
                WeakReference weakReference;
                Job job;
                while (elements.hasMoreElements()) {
                    weakReference = (WeakReference)elements.nextElement();
                    job = (Job)weakReference.get();
                    if (job != null) {
                        job.markInvalid();
                    }
                }
                vector.removeAllElements();
                this.createdJobs.remove(s);
            }
        }
    }
    
    public void invalidateAllCreatedJobs() {
        synchronized (this.createdJobs) {
            final Enumeration keys = this.createdJobs.keys();
            {
                String s;
                Vector vector;
                while (keys.hasMoreElements()) {
                    s = (String)keys.nextElement();
                    vector = (Vector)this.createdJobs.get(s);
                    if (vector != null) {
                        final Enumeration elements = vector.elements();
                        WeakReference weakReference;
                        Job job;
                        while (elements.hasMoreElements()) {
                            weakReference = (WeakReference)elements.nextElement();
                            job = (Job)weakReference.get();
                            if (job != null) {
                                job.markInvalid();
                            }
                        }
                        vector.removeAllElements();
                        this.createdJobs.remove(s);
                    }
                }
            }
        }
    }
    
    private boolean sameDefinition(JobDefinition jobDefinition, JobDefinition jobDefinition2) {
        boolean bl = this.validDefinition(jobDefinition);
        boolean bl2 = bl == this.validDefinition(jobDefinition2);
        return bl2 && (!bl || jobDefinition.sameDefinition(jobDefinition2, this));
    }
    
    private boolean validDefinition(final JobDefinition jobDefinition) {
        return jobDefinition.getJobClass(this) != null;
    }
    
    protected void checkJobClass(final Class clazz) throws JobConfigurationException {
        if (!Modifier.isPublic(clazz.getModifiers())) {
            final String string = clazz + " is not public";
            this.log(string, 0);
            throw new JobConfigurationException(string);
        }
        if (Modifier.isAbstract(clazz.getModifiers())) {
            final String string2 = clazz + " is abstract";
            this.log(string2, 0);
            throw new JobConfigurationException(string2);
        }
        try {
            clazz.getConstructor((Class[])null);
        }
        catch (final NoSuchMethodException ex) {
            final String string3 = "No public no-arg constructor in " + clazz;
            this.log(string3, 0);
            throw new JobConfigurationException(string3);
        }
        catch (final LinkageError linkageError) {
            final String string4 = "Could not load " + clazz + ": " + linkageError;
            this.log(string4, 0);
            throw new JobConfigurationException(string4, linkageError);
        }
        if (!Job.class.isAssignableFrom(clazz)) {
            final String string5 = "Not a Job class: " + clazz;
            this.log(string5, 0);
            throw new JobConfigurationException(string5);
        }
    }
    
    protected final void setRunnerReference(final Object o) {
        if (o instanceof Job) {
            ((Job)o).setRunner(this);
            return;
        }
        try {
            final Method method = o.getClass().getMethod("setRunner", new Class[] { JobRunner.class });
            if (method != null) {
                method.invoke(o, new Object[] { this });
            }
        }
        catch (final Throwable t) {}
    }
    
    public File resolveFile(final String s) {
        return JobRunner.FILE_UTILS.resolveFile(this.baseDir, s);
    }
    
    public synchronized void setUserProperty(final String s, final String s2) {
        this.log("Setting user property: " + s + " -> " + s2, 4);
        this.userProperties.put(s, s2);
    }
    
    public synchronized Object getUserProperty(final String s) {
        if (s == null) {
            return null;
        }
        return this.userProperties.get(s);
    }
    
    public Hashtable getUserProperties() {
        return new Hashtable(this.userProperties);
    }
    
    public void executeJob(String string) throws JobConfigurationException {
        if (string == null) {
            String string2 = "No job specified";
            throw new JobConfigurationException(string2);
        }
        Job job = this.createJob(string);
        if (job == null) {
            String string3 = "No definition of job " + string + " available";
            throw new JobConfigurationException(string3);
        }
        job.perform();
    }
    
    public void syncExec(final Job job) {
        if (job == null) {
            return;
        }
        job.perform();
    }
    
    public void asyncExec(Job job) {
        if (job == null) {
            return;
        }
        JobThread jobThread = new JobThread(job);
        jobThread.start();
    }
    
    public static synchronized IJobLogger getDefaultJobLogger(final boolean b) {
        if (JobRunner.LOGGER_INSTANCE == null) {
            if (b) {
                final TelnetLogger logger_INSTANCE = new TelnetLogger();
                logger_INSTANCE.setPort(10147);
                logger_INSTANCE.activateOptions();
                JobRunner.LOGGER_INSTANCE = logger_INSTANCE;
            }
            else {
                final DefaultLogger logger_INSTANCE2 = new DefaultLogger();
                logger_INSTANCE2.setOutputPrintStream(System.out);
                logger_INSTANCE2.setErrorPrintStream(System.err);
                JobRunner.LOGGER_INSTANCE = logger_INSTANCE2;
            }
        }
        return JobRunner.LOGGER_INSTANCE;
    }
    
    static {
        ERROR_DELEGATOR = new JobErrorTypeDelegate();
        FILE_UTILS = FileUtils.newFileUtils(JobRunner.ERROR_DELEGATOR);
        JobRunner.LOGGER_INSTANCE = null;
    }
    
    private static class JobTypeTable extends Hashtable
    {
        private static final long serialVersionUID = 1L;
        private JobRunner runner;
        
        public JobTypeTable(final JobRunner runner) {
            this.runner = runner;
        }
        
        public JobDefinition getDefinition(final String s) {
            return (JobDefinition)super.get(s);
        }
        
        public Object get(final Object o) {
            return this.getJobClass((String)o);
        }
        
        public Object create(final String s) {
            final JobDefinition definition = this.getDefinition(s);
            return (definition == null) ? null : definition.create(this.runner);
        }
        
        public Class getJobClass(final String s) {
            final JobDefinition definition = this.getDefinition(s);
            return (definition == null) ? null : definition.getJobClass(this.runner);
        }
        
        public boolean contains(final Object o) {
            boolean b = false;
            if (o instanceof Class) {
                for (Iterator iterator = this.values().iterator(); iterator.hasNext() && !b; b |= (((JobDefinition)iterator.next()).getJobClass(this.runner) == o)) {}
            }
            return b;
        }
        
        public boolean containsValue(final Object o) {
            return this.contains(o);
        }
    }
    
    private static class JobErrorTypeDelegate implements IErrorTypeDelegate
    {
        public RuntimeException createRuntimeException(final String s) {
            return new JobConfigurationException(s);
        }
        
        public RuntimeException createRuntimeException(final Throwable t) {
            return new JobConfigurationException(t);
        }
        
        public RuntimeException createRuntimeException(final String s, final Throwable t) {
            return new JobConfigurationException(s, t);
        }
    }
    
    private class JobThread extends Thread
    {
        private Job job;
        
        public JobThread(final Job job) {
            this.setName("Job-" + this.getName());
            this.setPriority(4);
            this.job = job;
        }
        
        public void run() {
            if (this.job != null) {
                try {
                    this.job.perform();
                }
                finally {
                    this.job = null;
                }
            }
        }
    }
}
