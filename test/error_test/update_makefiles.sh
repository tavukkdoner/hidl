#!/bin/bash

function write_file() {
    printf \
"genrule {
    name: \"hidl_error_test_gen\",
    tools: [
        \"hidl-gen\",
    ],
    cmd: "

    is_first_hal=true
    for package in $(find * -type f -name *.hal -print \
            | sed -rn 's/([A-Za-z_]*)\/([0-9]+\.[0-9]+)\/.*/\1@\2/p' | sort | uniq) ; do
        if [ "${is_first_hal}" = false ]; then
            printf " +\n         \"&&\" +\n         "
        fi
        printf \
"\"!(\$(location hidl-gen) -L check -r test:system/tools/hidl/test/error_test\" +
         \"    test.${package}  >/dev/null 2>&1)\""
        is_first_hal=false
    done

    # TODO(b/37575883)
    printf \
" +
         \"&&\" +
         \"echo 'int main(){return 0;}' > \$(genDir)/TODO_b_37575883.cpp\",
    out: [\"TODO_b_37575883.cpp\"]"

    printf ",\n    srcs: [\n"

    for hal in $(find * -type f -name *.hal -print | sort) ; do
        printf "        \"${hal}\",\n"
    done

    printf \
"    ],
}

cc_test_host {
    name: \"hidl_error_test\",
    generated_sources: [\"hidl_error_test_gen\"],
}
"
}

cd $ANDROID_BUILD_TOP
directory=system/tools/hidl/test/error_test/
if [ ! -d ${directory} ] ; then
  echo "Where is ${directory} ?";
  exit 1;
fi
cd ${directory} && write_file > Android.bp
