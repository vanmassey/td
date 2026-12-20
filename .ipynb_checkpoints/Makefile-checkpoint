# Makefile for td -- follows GNU Makefile Conventions.
# See: https://www.gnu.org/prep/standards/html_node/Makefile-Conventions.html

PACKAGE = td
VERSION = 1.0
PACKAGE_BUGREPORT = https://github.com/vanmassey/td/issues
PACKAGE_URL = https://github.com/vanmassey/td

-include config.mk

CC = gcc
INSTALL ?= install
INSTALL_PROGRAM ?= $(INSTALL)
INSTALL_DATA ?= $(INSTALL) -m 644

prefix ?= /usr/local
exec_prefix ?= $(prefix)
bindir ?= $(exec_prefix)/bin
datarootdir ?= $(prefix)/share
mandir ?= $(datarootdir)/man
man1dir ?= $(mandir)/man1
srcdir = src

DESTDIR ?=

ifeq ($(origin EXEEXT),undefined)
  ifeq ($(OS),Windows_NT)
    EXEEXT = .exe
  else
    EXEEXT =
  endif
endif

CPPFLAGS += -DHAVE_CONFIG_H -I$(srcdir)
CFLAGS ?= -g -O2
CFLAGS += -Wall -Wextra

.PHONY: all install install-strip installdirs uninstall \
        clean distclean mostlyclean maintainer-clean \
        dist check installcheck

all: $(srcdir)/$(PACKAGE)$(EXEEXT)

$(srcdir)/$(PACKAGE)$(EXEEXT): $(srcdir)/td.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $(srcdir)/td.c

install: all installdirs
	$(INSTALL_PROGRAM) $(srcdir)/$(PACKAGE)$(EXEEXT) \
	  $(DESTDIR)$(bindir)/$(PACKAGE)$(EXEEXT)
	$(INSTALL_DATA) doc/td.1 $(DESTDIR)$(man1dir)/td.1

install-strip: all installdirs
	$(INSTALL_PROGRAM) -s $(srcdir)/$(PACKAGE)$(EXEEXT) \
	  $(DESTDIR)$(bindir)/$(PACKAGE)$(EXEEXT)
	$(INSTALL_DATA) doc/td.1 $(DESTDIR)$(man1dir)/td.1

installdirs:
	mkdir -p $(DESTDIR)$(bindir) $(DESTDIR)$(man1dir)

uninstall:
	rm -f $(DESTDIR)$(bindir)/$(PACKAGE)$(EXEEXT)
	rm -f $(DESTDIR)$(man1dir)/td.1

clean:
	rm -f $(srcdir)/$(PACKAGE)$(EXEEXT) $(srcdir)/*.o

mostlyclean: clean

distclean: clean
	rm -f config.mk config.status

maintainer-clean: distclean
	@echo 'This command is intended for maintainers to use; it'
	@echo 'deletes files that may need special tools to rebuild.'

DISTFILES = README AUTHORS COPYING NEWS ChangeLog INSTALL THANKS Makefile configure \
            src/td.c src/config.h doc/td.1 tests/test-td.sh contrib/td.cmd
distdir = $(PACKAGE)-$(VERSION)

dist: $(DISTFILES)
	rm -rf $(distdir)
	mkdir $(distdir) $(distdir)/src $(distdir)/doc $(distdir)/tests $(distdir)/contrib
	cp README AUTHORS COPYING NEWS ChangeLog INSTALL THANKS Makefile configure $(distdir)
	cp src/td.c src/config.h $(distdir)/src
	cp doc/td.1 $(distdir)/doc
	cp tests/test-td.sh $(distdir)/tests
	cp contrib/td.cmd $(distdir)/contrib
	tar czf $(distdir).tar.gz $(distdir)
	rm -rf $(distdir)

check: all
	$(SHELL) tests/test-td.sh "$(srcdir)/$(PACKAGE)$(EXEEXT)"

installcheck:
	$(DESTDIR)$(bindir)/$(PACKAGE)$(EXEEXT) --version
