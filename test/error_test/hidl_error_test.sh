#!/bin/bash

readonly HIDL_ERROR_TEST_DIR='system/tools/hidl/test/error_test'

for i in $(ls -d $HIDL_ERROR_TEST_DIR/*/); do
  hidl-gen -L check -r test:$HIDL_ERROR_TEST_DIR test.${i%%/}@1.0 >/dev/null 2>&1
  if [ $? -ne 1 ]; then
    printf "FAIL: %s\n" ${i%%/}
    exit 1;
  fi
done
