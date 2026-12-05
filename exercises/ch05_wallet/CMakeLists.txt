# std::expected needs C++23 *and* a standard library that ships it
# (GCC 12+ in practice 13+, Clang 16+ with libc++, or Clang with a new-enough libstdc++, MSVC 2022 17.3+).
# Probe the real toolchain; skip the chapter instead of breaking the whole build.
include(CheckCXXSourceCompiles)
# The probe result is cached; forget it so changing LCT_CXX_STANDARD re-tests.
unset(LCT_HAS_STD_EXPECTED CACHE)
check_cxx_source_compiles("
  #include <expected>
  int main() {
    std::expected<int, int> e{1};
    return *e - 1;
  }" LCT_HAS_STD_EXPECTED)

if(NOT LCT_HAS_STD_EXPECTED)
  message(STATUS "Skipping ch05_wallet: this compiler/standard-library setup has no std::expected "
                 "(C++${CMAKE_CXX_STANDARD}). Use C++23 with GCC 13+, or Clang with libc++.")
  return()
endif()

add_chapter(ch05_wallet
  SOURCES wallet.cpp
  TESTS wallet_test.cpp)
