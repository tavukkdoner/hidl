#!/bin/bash

readonly HIDL_ERROR_TEST_DIR='system/tools/hidl/test/error_test'

for dir in $(ls -d $HIDL_ERROR_TEST_DIR/*/); do
  package=$(basename $dir)
  hidl-gen -L check -r test:$HIDL_ERROR_TEST_DIR test.${package%%/}@1.0 >/dev/null 2>&1
  if [ $? -ne 1 ]; then
    printf "FAIL: %s\n" ${package%%/}
    exit 1;
  fi
done
