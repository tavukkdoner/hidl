#!/bin/bash

# Run hidl-gen against errors/syntax/1.0/IEx1.hal to ensure it detects as many
# syntax errors as possible.

if [ ! -d system/tools/hidl/test/errors/syntax/1.0 ] ; then
  echo "Where is system/tools/hidl/test/errors/syntax/1.0?";
  exit 1;
fi

# TODO(b/33276472)
if [ ! -d system/libhidl/transport ] ; then
  echo "Where is system/libhidl/transport?";
  exit 1;
fi

hidl-gen -Lc++ -rtests:system/tools/hidl/test -randroid.hidl:system/libhidl/transport \
    -o ~/temp tests.errors.syntax@1.0 2>&1 | diff system/tools/hidl/test/errors.output -

if [ $? -eq 0 ]; then
    echo Success.
fi
