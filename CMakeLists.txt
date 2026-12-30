cmake_minimum_required(VERSION 3.20)
project(xila_native_application LANGUAGES C)

if(NOT XILA_SDK_ROOT)
  message(FATAL_ERROR "Configure with the Xila SDK's xila-toolchain.cmake.")
endif()
if(NOT XILA_APP_NAME)
  set(XILA_APP_NAME hello)
endif()
# The program in src/: main prints text, window opens a window with a button.
if(NOT XILA_APP_PROGRAM)
  set(XILA_APP_PROGRAM main)
endif()

# A program with the extension .cpp is C++. The toolchain file configures C only, so
# compile C++ with its compiler and flags. The SDK has no C++ library: it has no exceptions,
# no run-time type information and no guard for the static variables of a function.
set(XILA_APP_SOURCE "src/${XILA_APP_PROGRAM}.c")
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/${XILA_APP_PROGRAM}.cpp")
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${XILA_APP_SOURCE}")
    message(FATAL_ERROR "Keep only one of ${XILA_APP_SOURCE} and ${XILA_APP_SOURCE}pp.")
  endif()
  set(XILA_APP_SOURCE "src/${XILA_APP_PROGRAM}.cpp")
  set(CMAKE_CXX_COMPILER "${CMAKE_C_COMPILER}")
  set(CMAKE_CXX_FLAGS_INIT "${CMAKE_C_FLAGS_INIT} -fno-exceptions -fno-rtti -fno-threadsafe-statics")
  set(CMAKE_CXX_FLAGS_MINSIZEREL_INIT "-Os")
  enable_language(CXX)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# One object library feeds both outputs: the loadable static-PIE ELF below and the
# statically linked archive that `mise run build:linked` packs with Core's link-archive.
# The toolchain compiles every object with -fPIE, which both links accept.
add_library("${XILA_APP_NAME}_objects" OBJECT "${XILA_APP_SOURCE}")
target_compile_features("${XILA_APP_NAME}_objects" PRIVATE c_std_11)
file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/objects.txt"
  CONTENT "$<JOIN:$<TARGET_OBJECTS:${XILA_APP_NAME}_objects>,\n>\n")
add_executable("${XILA_APP_NAME}" $<TARGET_OBJECTS:${XILA_APP_NAME}_objects>)
# The link rule of the SDK is the rule for C.
set_target_properties("${XILA_APP_NAME}" PROPERTIES LINKER_LANGUAGE C)
