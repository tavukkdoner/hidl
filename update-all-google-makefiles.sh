#!/bin/bash

# TODO(b/35570956): replace makefile generation with something like 'hidl_interface' in a Soong module

./system/libhidl/update-makefiles.sh
./hardware/interfaces/update-makefiles.sh
./frameworks/hardware/interfaces/update-makefiles.sh
./system/hardware/interfaces/update-makefiles.sh

./system/tools/hidl/test/vendor/1.0/update-makefile.sh
