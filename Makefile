# dynfetch - animated ASCII system fetch for Linux
# https://github.com/BDadmehr0/dynfetch

CC      ?= cc
CFLAGS  ?= -O2
CFLAGS  += -std=gnu11 -Wall -Wextra
LDLIBS  += -lm
PREFIX  ?= /usr/local
BINDIR   = $(DESTDIR)$(PREFIX)/bin
SHAREDIR = $(DESTDIR)$(PREFIX)/share/dynfetch

SRCS = src/main.c src/util.c src/color.c src/options.c \
       src/logo.c src/info.c src/display.c
HDRS = src/dynfetch.h

all: dynfetch

dynfetch: $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -o $@ $(SRCS) $(LDFLAGS) $(LDLIBS)

clean:
	rm -f dynfetch
	rm -rf frames

install: dynfetch
	install -d $(BINDIR)
	install -m755 dynfetch $(BINDIR)/dynfetch
	install -d $(SHAREDIR)/animations
	install -m644 animations/*.anim $(SHAREDIR)/animations/
	install -d $(SHAREDIR)/presets
	install -m644 presets/*.conf $(SHAREDIR)/presets/

uninstall:
	rm -f $(BINDIR)/dynfetch
	rm -rf $(SHAREDIR)

test: dynfetch test-i18n
	./tests/smoke.sh

# documentation-only check: translations exist and their links resolve
test-i18n:
	./scripts/check-translations.sh

.PHONY: all clean install uninstall test test-i18n
