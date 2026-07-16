#!/bin/sh

cmake -B build && cmake --build build && ./build/tests/ConfigHandlerTests -v
