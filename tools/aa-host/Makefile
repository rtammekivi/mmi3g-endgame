CC := gcc
CFLAGS := -O2 -g -Wall -DAA_TEST_SERVER -I$(ROOT)/src/aad -I$(MBEDTLS)/include -DMBEDTLS_CONFIG_FILE='"tls_config.h"'
USB_CFLAGS := $(shell pkg-config --cflags libusb-1.0)
USB_LIBS := $(shell pkg-config --libs libusb-1.0) -Wl,-rpath,$(shell pkg-config --variable=libdir libusb-1.0)
TLS := $(patsubst $(MBEDTLS)/library/%.c,mbedtls/%.o,$(wildcard $(MBEDTLS)/library/*.c))
AA := aa.o pb.o hu_cert.o

all: $(OUT)/aa-host $(OUT)/aa_loop

test: $(OUT)/aa_loop
	$(OUT)/aa_loop

mbedtls/%.o: $(MBEDTLS)/library/%.c $(ROOT)/src/aad/tls_config.h
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -w -c -o $@ $<

%.o: $(ROOT)/src/aad/%.c $(wildcard $(ROOT)/src/aad/*.h)
	$(CC) $(CFLAGS) -c -o $@ $<

%.o: $(ROOT)/tools/aa-host/%.c $(wildcard $(ROOT)/src/aad/*.h)
	$(CC) $(CFLAGS) $(USB_CFLAGS) -c -o $@ $<

$(OUT)/aa-host: aa-host.o $(AA) $(TLS)
	$(CC) -o $@ $^ $(USB_LIBS)

$(OUT)/aa_loop: aa_loop.o $(AA) $(TLS)
	$(CC) -o $@ $^

.PHONY: all test
