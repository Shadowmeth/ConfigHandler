#!/bin/sh

cmake -B build -DCMAKE_POLICY_VERSION_MINIMUM=3.5 && cmake --build build && ./build/tests/ConfigHandlerTests -v
