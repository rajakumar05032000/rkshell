.PHONY: clean configure build test run

threads := $(shell nproc)

BUILD_DIR := build


clean:
	rm -rf ${BUILD_DIR}


configure:
	cmake -S . -B ${BUILD_DIR}


# Incremental on purpose: deleting BUILD_DIR here would force CMake to
# re-download GoogleTest on every single build.
build: configure
	cmake --build ${BUILD_DIR} --parallel ${threads}


# Only builds the test target, so the tokenizer tests can run even while
# the rest of the project does not compile.
test: configure
	cmake --build ${BUILD_DIR} --target rkshell_tests --parallel ${threads}
	cd ${BUILD_DIR} && ctest --output-on-failure


run: build
	${BUILD_DIR}/rkshell
