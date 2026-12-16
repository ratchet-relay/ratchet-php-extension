dnl config.m4 for the ratchet extension: the PHP client for Ratchet Server.
dnl
dnl The extension wraps librr_client, the C client library of ratchet-server. A
dnl `cmake --install` of the server puts its files in one prefix:
dnl
dnl   <prefix>/include/ratchet/client/rr_client.h
dnl   <prefix>/lib/librr_client.{so,dylib}   (or lib64, per PHP_LIBDIR)
dnl
dnl DIR may also be a ratchet-server source folder that has been built: the
dnl header is then in DIR/include and the library in DIR/build/src/client.
dnl
dnl Without DIR, pkg-config is asked first: cmake --install puts librr_client.pc
dnl (and librr_protobuf.pc) in <libdir>/pkgconfig. When pkg-config does not know
dnl the library, the usual prefixes are searched.
dnl
dnl   phpize
dnl   ./configure --with-ratchet[=DIR] [--enable-ratchet-protobuf]
dnl   make && make test

PHP_ARG_WITH([ratchet],
  [for Ratchet client support],
  [AS_HELP_STRING([[--with-ratchet[=DIR]]],
    [Include the Ratchet client. DIR is the install prefix of librr_client, or a built ratchet-server source folder])])

PHP_ARG_ENABLE([ratchet-protobuf],
  [whether to build the protobuf schema classes],
  [AS_HELP_STRING([--enable-ratchet-protobuf],
    [Build ProtobufSchemas and CompiledSchema, which need librr_protobuf of the same server next to librr_client])],
  [no], [no])

dnl The lowest librr_client the extension builds against. The API of
dnl librr_client is unstable until the wire format is frozen: raise these with
dnl every change to rr_client.h that the extension uses.
RATCHET_RRC_MIN_MAJOR=0
RATCHET_RRC_MIN_MINOR=1

if test "$PHP_RATCHET" != "no"; then
  RATCHET_HEADER="ratchet/client/rr_client.h"

  dnl The include root (the folder that holds ratchet/) and the library folder.
  RATCHET_INCDIR=
  RATCHET_LIBDIR=
  RATCHET_PKGCONFIG=no

  dnl Without DIR, ask pkg-config. Its paths are used only when the files are there.
  if test "$PHP_RATCHET" = "yes"; then
    PKG_PROG_PKG_CONFIG
    if test -n "$PKG_CONFIG"; then
      AC_MSG_CHECKING([for librr_client with pkg-config])
      if $PKG_CONFIG --exists librr_client; then
        RATCHET_PC_INCDIR=`$PKG_CONFIG --variable=includedir librr_client`
        RATCHET_PC_LIBDIR=`$PKG_CONFIG --variable=libdir librr_client`
        if test -r "$RATCHET_PC_INCDIR/$RATCHET_HEADER" &&
           { test -r "$RATCHET_PC_LIBDIR/librr_client.$SHLIB_SUFFIX_NAME" ||
             test -r "$RATCHET_PC_LIBDIR/librr_client.so" ||
             test -r "$RATCHET_PC_LIBDIR/librr_client.dylib"; }; then
          RATCHET_INCDIR=$RATCHET_PC_INCDIR
          RATCHET_LIBDIR=$RATCHET_PC_LIBDIR
          RATCHET_PKGCONFIG=yes
          AC_MSG_RESULT([found in $RATCHET_LIBDIR])
        else
          AC_MSG_RESULT([listed, but $RATCHET_PC_INCDIR/$RATCHET_HEADER or the library in $RATCHET_PC_LIBDIR is missing])
        fi
      else
        AC_MSG_RESULT([no])
      fi
    fi
  fi

  if test "$RATCHET_PKGCONFIG" = "no"; then
    dnl Find the prefix: the one given, else the usual places.
    if test "$PHP_RATCHET" != "yes"; then
      RATCHET_SEARCH="$PHP_RATCHET"
    else
      RATCHET_SEARCH="/usr/local /usr /opt/homebrew /opt/local"
    fi

    AC_MSG_CHECKING([for $RATCHET_HEADER])
    RATCHET_DIR=
    for i in $RATCHET_SEARCH; do
      if test -r "$i/include/$RATCHET_HEADER"; then
        dnl Absolute, so the -L flag and the rpath work from any folder.
        RATCHET_DIR=`cd "$i" && pwd`
        break
      fi
    done

    if test -z "$RATCHET_DIR"; then
      AC_MSG_RESULT([not found])
      AC_MSG_ERROR([Cannot find $RATCHET_HEADER. Install librr_client from ratchet-server (cmake --install) and pass its prefix: --with-ratchet=DIR, or make its librr_client.pc known to pkg-config (PKG_CONFIG_PATH)])
    fi
    AC_MSG_RESULT([found in $RATCHET_DIR])
    RATCHET_INCDIR="$RATCHET_DIR/include"

    dnl The library is in lib, or in lib64 on some Linux systems. In a server
    dnl source folder it is in build/src/client.
    for l in $PHP_LIBDIR lib lib64 build/src/client; do
      if test -r "$RATCHET_DIR/$l/librr_client.$SHLIB_SUFFIX_NAME" ||
         test -r "$RATCHET_DIR/$l/librr_client.so" ||
         test -r "$RATCHET_DIR/$l/librr_client.dylib"; then
        RATCHET_LIBDIR="$RATCHET_DIR/$l"
        break
      fi
    done

    if test -z "$RATCHET_LIBDIR"; then
      AC_MSG_ERROR([Found $RATCHET_HEADER in $RATCHET_DIR/include but no librr_client in $RATCHET_DIR/lib, $RATCHET_DIR/lib64 or $RATCHET_DIR/build/src/client (build the server first)])
    fi
  fi

  dnl The header must be new enough.
  AC_MSG_CHECKING([for librr_client >= $RATCHET_RRC_MIN_MAJOR.$RATCHET_RRC_MIN_MINOR])
  old_CPPFLAGS=$CPPFLAGS
  CPPFLAGS="$CPPFLAGS -I$RATCHET_INCDIR"
  AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[
#include <$RATCHET_HEADER>
#if !defined(RRC_VERSION_MAJOR) || !defined(RRC_VERSION_MINOR)
# error no version
#elif RRC_VERSION_MAJOR != $RATCHET_RRC_MIN_MAJOR || RRC_VERSION_MINOR < $RATCHET_RRC_MIN_MINOR
# error too old
#endif
  ]], [])],
    [AC_MSG_RESULT([yes])],
    [AC_MSG_RESULT([no])
     AC_MSG_ERROR([librr_client in $RATCHET_INCDIR is not compatible: the extension needs version $RATCHET_RRC_MIN_MAJOR.x with x >= $RATCHET_RRC_MIN_MINOR])])
  CPPFLAGS=$old_CPPFLAGS

  dnl The library must link: rrc_connect is the entry point of every connection.
  PHP_CHECK_LIBRARY([rr_client], [rrc_connect],
    [
      PHP_ADD_INCLUDE([$RATCHET_INCDIR])
      PHP_ADD_LIBRARY_WITH_PATH([rr_client], [$RATCHET_LIBDIR], [RATCHET_SHARED_LIBADD])
      AC_DEFINE([HAVE_RATCHET], [1], [Have the Ratchet client library])
    ],
    [AC_MSG_ERROR([librr_client in $RATCHET_LIBDIR does not link (no rrc_connect). Check that it was built for this architecture.])],
    [-L$RATCHET_LIBDIR])

  dnl librr_client changes without a new version of its header: look for its newest symbol,
  dnl rrc_sample_header (ratchet-server 6da5263, where rrc_sample returned headers). It is newer
  dnl than the 40-byte SERVER_HELLO of 2459857, so a library that has it speaks that hello too.
  dnl The refusal of a repeated header name (21405ea) brought no symbol: OutgoingMessage refuses
  dnl a repeat itself, so an older library sends nothing the server refuses either.
  PHP_CHECK_LIBRARY([rr_client], [rrc_sample_header],
    [],
    [AC_MSG_ERROR([librr_client in $RATCHET_LIBDIR is too old: it has no rrc_sample_header. Build ratchet-server 6da5263 or later])],
    [-L$RATCHET_LIBDIR])

  dnl The classes that use librr_protobuf are built only when asked for: without them the
  dnl extension needs librr_client alone.
  RATCHET_SOURCES="ratchet.c ratchet_admin.c ratchet_client.c ratchet_cluster.c ratchet_consumer.c ratchet_exception.c ratchet_values.c"

  if test "$PHP_RATCHET_PROTOBUF" != "no"; then
    dnl librr_protobuf, the library of the rr_protobuf extension of the server: its headers are in
    dnl include/ratchet/rr_protobuf, or in src/extension/rr_protobuf of a server source folder.
    dnl When pkg-config found librr_client, it is asked for librr_protobuf too.
    RATCHET_PB_INCDIR=
    RATCHET_PB_LIBDIR=
    if test "$RATCHET_PKGCONFIG" = "yes"; then
      AC_MSG_CHECKING([for librr_protobuf with pkg-config])
      if $PKG_CONFIG --exists librr_protobuf; then
        RATCHET_PB_INCSEARCH="`$PKG_CONFIG --variable=includedir librr_protobuf`/ratchet/rr_protobuf"
        RATCHET_PB_LIBSEARCH=`$PKG_CONFIG --variable=libdir librr_protobuf`
        AC_MSG_RESULT([yes])
      else
        AC_MSG_RESULT([no])
        AC_MSG_ERROR([pkg-config knows librr_client but not librr_protobuf: install librr_protobuf of the same server])
      fi
    else
      RATCHET_PB_INCSEARCH="$RATCHET_DIR/include/ratchet/rr_protobuf $RATCHET_DIR/src/extension/rr_protobuf"
      RATCHET_PB_LIBSEARCH=
      for l in $PHP_LIBDIR lib lib64 build/src/extension/rr_protobuf; do
        RATCHET_PB_LIBSEARCH="$RATCHET_PB_LIBSEARCH $RATCHET_DIR/$l"
      done
    fi

    AC_MSG_CHECKING([for rr_protobuf_blob.h])
    for i in $RATCHET_PB_INCSEARCH; do
      if test -r "$i/rr_protobuf_blob.h"; then
        RATCHET_PB_INCDIR="$i"
        break
      fi
    done

    if test -z "$RATCHET_PB_INCDIR"; then
      AC_MSG_RESULT([not found])
      AC_MSG_ERROR([Cannot find rr_protobuf_blob.h in $RATCHET_PB_INCSEARCH: the server is too old to have librr_protobuf])
    fi
    AC_MSG_RESULT([found in $RATCHET_PB_INCDIR])

    for l in $RATCHET_PB_LIBSEARCH; do
      if test -r "$l/librr_protobuf.$SHLIB_SUFFIX_NAME" ||
         test -r "$l/librr_protobuf.so" ||
         test -r "$l/librr_protobuf.dylib"; then
        RATCHET_PB_LIBDIR="$l"
        break
      fi
    done

    if test -z "$RATCHET_PB_LIBDIR"; then
      AC_MSG_ERROR([Found the headers of librr_protobuf but no librr_protobuf in $RATCHET_PB_LIBSEARCH (build the server first)])
    fi

    PHP_CHECK_LIBRARY([rr_protobuf], [rr_pb_bundle_encode],
      [
        PHP_ADD_INCLUDE([$RATCHET_PB_INCDIR])
        dnl In an installed prefix both libraries are in one folder: its -L and rpath are there.
        if test "$RATCHET_PB_LIBDIR" = "$RATCHET_LIBDIR"; then
          PHP_ADD_LIBRARY([rr_protobuf], [], [RATCHET_SHARED_LIBADD])
        else
          PHP_ADD_LIBRARY_WITH_PATH([rr_protobuf], [$RATCHET_PB_LIBDIR], [RATCHET_SHARED_LIBADD])
        fi
      ],
      [AC_MSG_ERROR([librr_protobuf in $RATCHET_PB_LIBDIR does not link (no rr_pb_bundle_encode). Check that it was built for this architecture.])],
      [-L$RATCHET_PB_LIBDIR])

    AC_DEFINE([HAVE_RATCHET_PROTOBUF], [1], [Have librr_protobuf: the protobuf schema classes are built])
    RATCHET_SOURCES="$RATCHET_SOURCES ratchet_protobuf.c"
  fi

  PHP_SUBST([RATCHET_SHARED_LIBADD])

  dnl The library and the server are C11: the extension is too.
  PHP_NEW_EXTENSION([ratchet],
    [$RATCHET_SOURCES],
    [$ext_shared],,
    [-std=c11 -DZEND_ENABLE_STATIC_TSRMLS_CACHE=1])
fi
