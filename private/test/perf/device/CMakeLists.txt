cmake_minimum_required(VERSION 3.20)
project(SmartGridPerf LANGUAGES CXX OBJCXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OBJCXX_STANDARD 17)
get_filename_component(REPO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../../.." ABSOLUTE)
set(SMARTGRID_PERF_DSP_ROOT "${REPO_ROOT}" CACHE PATH "Checkout whose synth and DSP headers are measured")
if(NOT CMAKE_SYSTEM_NAME STREQUAL "iOS")
    message(FATAL_ERROR "Use the root perf-ipad-build target for this iOS app")
endif()
execute_process(COMMAND git -C "${SMARTGRID_PERF_DSP_ROOT}" rev-parse HEAD
    OUTPUT_VARIABLE PERF_COMMIT OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND git -C "${SMARTGRID_PERF_DSP_ROOT}" status --porcelain --untracked-files=normal
    OUTPUT_VARIABLE PERF_STATUS OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
set(PERF_DIRTY false)
if(PERF_STATUS)
    set(PERF_DIRTY true)
endif()
configure_file(BuildInfo.hpp.in BuildInfo.hpp @ONLY)
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/SmartGridBuildInfo.hpp"
    "#pragma once\nnamespace SmartGridBuildInfo { inline constexpr char x_gitCommitSha[] = \"${PERF_COMMIT}\"; }\n")
add_executable(SmartGridPerf MACOSX_BUNDLE Main.mm Cases.cpp ButterworthCase.cpp PartialMachineCase.cpp
    SynthRigCase.cpp ../density.cpp ../responses.cpp)
set(LADDER_RESPONSE "${REPO_ROOT}/JUCE/SmartGridOne/Assets/NaiveReuppingLadderResponse.bin")
set(STRESS_PATCH "${REPO_ROOT}/private/test/perf/fixtures/modulation-stress.json")
target_sources(SmartGridPerf PRIVATE "${LADDER_RESPONSE}" "${STRESS_PATCH}")
set_source_files_properties("${LADDER_RESPONSE}" "${STRESS_PATCH}" PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
target_include_directories(SmartGridPerf PRIVATE "${SMARTGRID_PERF_DSP_ROOT}/private/test"
    "${SMARTGRID_PERF_DSP_ROOT}/private/src" "${SMARTGRID_PERF_DSP_ROOT}/formal/DSP/generated" "${CMAKE_CURRENT_BINARY_DIR}")
target_sources(SmartGridPerf PRIVATE NonagonCase.cpp)
target_compile_definitions(SmartGridPerf PRIVATE SMARTGRID_PERF_NONAGON=1)
target_compile_options(SmartGridPerf PRIVATE -fno-fast-math -ffp-contract=off -O3 -funroll-loops "$<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc>")
target_compile_definitions(SmartGridPerf PRIVATE NDEBUG=1)
target_link_libraries(SmartGridPerf PRIVATE "-framework UIKit" "-framework Foundation" "-framework CoreFoundation")
set_target_properties(SmartGridPerf PROPERTIES
    MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in"
    XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "com.theallelectricsmartgrid.perf"
    XCODE_ATTRIBUTE_CODE_SIGN_STYLE Automatic
    XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "2"
    XCODE_ATTRIBUTE_LLVM_LTO YES
    XCODE_ATTRIBUTE_GCC_OPTIMIZATION_LEVEL 3
    XCODE_ATTRIBUTE_DEBUG_INFORMATION_FORMAT "dwarf-with-dsym")
