#include <sys/neutrino.h>
#include <stdint.h>
#include <jni.h>
#include <unistd.h>
#include <pthread.h>













JNIEXPORT jint JNICALL Java_com_harmanbecker_mocca_trace_common_SystemUtil_getCurrentThreadIdImpl(JNIEnv *env, jclass _class) {

	return pthread_self();



}







JNIEXPORT jint JNICALL Java_com_harmanbecker_mocca_trace_common_SystemUtil_getProcessIdImpl(JNIEnv *env, jclass _class) {

	return getpid();



}







JNIEXPORT jint JNICALL Java_com_harmanbecker_mocca_trace_common_SystemUtil_getTimeStampImpl(JNIEnv *env, jclass _class) {






	uint64_t time = 0;
	int ret = ClockTime_r(CLOCK_MONOTONIC, NULL, &time);
	if (ret == 0)
	{

		return time / 1000000;
	}

	return 0;

}
