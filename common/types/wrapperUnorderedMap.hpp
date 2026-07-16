#pragma once

/*
 * WrapperFunctional.hpp
 * =====================
 *
 * Purpose:
 * CppUTest redefines the C++ 'new' keyword for memory leak detection:
 *
 *     #define new new(__FILE__, __LINE__)
 *
 * This macro interferes with some C++ standard library headers,
 * particularly <unordered_map>, causing compilation failures when
 * std::function is used.
 *
 * This wrapper temporarily disables the CppUTest 'new' macro while
 * including <unordered_map>, then restores it afterwards.
 *
 * Use this wrapper instead of including <unordered_map> directly in
 * project source files.
 */

#ifdef new
#undef new
#define EPSS_RESTORE_NEW_MACRO
#endif

#include <unordered_map>

#ifdef EPSS_RESTORE_NEW_MACRO
#define new new (__FILE__, __LINE__)
#undef EPSS_RESTORE_NEW_MACRO
#endif