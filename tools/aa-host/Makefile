CC := gcc
CFLAGS := -O2 -g -Wall -DAA_TEST_SERVER -I$(ROOT)/src/aad -I$(MBEDTLS)/include -DMBEDTLS_CONFIG_FILE='"tls_config.h"'
USB_CFLAGS := $(shell pkg-config --cflags libusb-1.0)
USB_LIBS := $(shell pkg-config --libs libusb-1.0) -Wl,-rpath,$(shell pkg-config --variable=libdir libusb-1.0)
TLS := $(patsubst $(MBEDTLS)/library/%.c,mbedtls/%.o,$(wildcard $(MBEDTLS)/library/*.c))
AA := aa.o pb.o gps.o ch5.o wheel.o rgi.o media.o hu_cert.o

all: $(OUT)/aa-host $(OUT)/aa-phone $(OUT)/aa_loop $(OUT)/adbfwd $(OUT)/feed_test $(OUT)/key_test

test: $(OUT)/aa_loop $(OUT)/feed_test $(OUT)/key_test
	$(OUT)/aa_loop
	$(OUT)/aa_loop 1
	$(OUT)/aa_loop 2
	$(OUT)/aa_loop 0 hold
	$(OUT)/aa_loop 0 rotary
	$(OUT)/feed_test
	$(OUT)/key_test $(OUT)

mbedtls/%.o: $(MBEDTLS)/library/%.c $(ROOT)/src/aad/tls_config.h
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -w -c -o $@ $<

%.o: $(ROOT)/src/aad/%.c $(wildcard $(ROOT)/src/aad/*.h)
	$(CC) $(CFLAGS) -c -o $@ $<

%.o: $(ROOT)/tools/aa-host/%.c $(wildcard $(ROOT)/src/aad/*.h)
	$(CC) $(CFLAGS) $(USB_CFLAGS) -c -o $@ $<

$(OUT)/aa-host: aa-host.o $(AA) $(TLS)
	$(CC) -o $@ $^ $(USB_LIBS) -lm

adbfwd.o: $(ROOT)/tools/aa-host/adbfwd.c $(ROOT)/src/adblink/adb.h
	$(CC) -O2 -g -Wall -I$(ROOT)/src/adblink $(USB_CFLAGS) -c -o $@ $<

key_test.o: $(ROOT)/tools/aa-host/key_test.c $(ROOT)/src/adblink/adb.h
	$(CC) -O2 -g -Wall -I$(ROOT)/src/adblink -c -o $@ $<

adb-%.o: $(ROOT)/src/adblink/%.c $(ROOT)/src/adblink/adb.h
	$(CC) -O2 -g -Wall -I$(ROOT)/src/adblink -c -o $@ $<

$(OUT)/adbfwd: adbfwd.o adb-adb.o adb-rsa.o
	$(CC) -o $@ $^ $(USB_LIBS) -lpthread

$(OUT)/key_test: key_test.o adb-adb.o adb-rsa.o adb-keygen.o adb-sha256.o adb-entropy.o adb-auth.o
	$(CC) -o $@ $^ -lpthread

$(OUT)/aa_loop: aa_loop.o $(AA) focus.o audiocfg.o resample.o $(TLS)
	$(CC) -o $@ $^ -lpthread

$(OUT)/aa-phone: aa_phone.o pb.o hu_cert.o $(TLS)
	$(CC) -o $@ $^ -lm

$(OUT)/feed_test: feed_test.o feed.o
	$(CC) -o $@ $^

.PHONY: all test
