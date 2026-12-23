cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
# ---------------------------------------------------------------------------
# 工程名自动取「当前目录名」，复制模板到新目录后无需修改任何文件：
#   RP_BASE_CMAKE/  ->  CMAKE_PROJECT_NAME = RP_BASE_CMAKE
#   产物同步为 build/RP_BASE_CMAKE.elf，run.sh / flash 会自动跟随
# 如需固定名字，把下面两行换成 set(CMAKE_PROJECT_NAME 你的名字)
# ---------------------------------------------------------------------------
get_filename_component(_AUTO_PROJECT_NAME "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
set(CMAKE_PROJECT_NAME "${_AUTO_PROJECT_NAME}")

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# ============================================================
# 用户 BSP / APP 代码
#
#   BSP/  : 板级支持（按键、LED、串口等驱动），头文件与 .c 放同一目录
#   APP/  : 应用层代码，可自由建子目录
#
# 用 GLOB_RECURSE + CONFIGURE_DEPENDS 自动收集源文件：
#   新增 .c 后无需改本文件，cmake 会自动重新配置
# ============================================================
file(GLOB_RECURSE BSP_SOURCES CONFIGURE_DEPENDS
     ${CMAKE_CURRENT_SOURCE_DIR}/BSP/*.c
)
file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS
     ${CMAKE_CURRENT_SOURCE_DIR}/APP/*.c
)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    ${BSP_SOURCES}
    ${APP_SOURCES}
)

# ============================================================
# HAL 驱动源文件
#
# 默认策略（推荐）：自动收录 Drivers/STM32L4xx_HAL_Driver/Src 下所有
#   stm32l4xx_hal_*.c，再和 CubeMX 生成的清单做差集，永远不会漏。
#   未在 stm32l4xx_hal_conf.h 中打开的模块，其 .c 编译出来是空文件，
#   既不占 Flash 也不增加运行时开销；未被调用的函数还会被 --gc-sections 丢掉。
#
# 想改回"手动只加需要的"：cmake -DHAL_AUTO_ALL_SOURCES=OFF ..
# ============================================================
option(HAL_AUTO_ALL_SOURCES "自动编译 Drivers 下全部 HAL 驱动，避免漏加 .c" ON)

if(HAL_AUTO_ALL_SOURCES)

  file(GLOB _HAL_ALL_SOURCES CONFIGURE_DEPENDS
       ${CMAKE_CURRENT_SOURCE_DIR}/Drivers/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_*.c)

  # CubeMX 已经编译过的文件，必须排除，否则 OBJECT 库 + 主程序各编译一份 → multiple definition
  get_target_property(_HAL_CUBE_SOURCES STM32_Drivers SOURCES)
  if(NOT _HAL_CUBE_SOURCES)
    set(_HAL_CUBE_SOURCES "")
  endif()

  set(_HAL_CUBE_NORM "")
  foreach(_f ${_HAL_CUBE_SOURCES})
    get_filename_component(_f_abs "${_f}" ABSOLUTE)
    list(APPEND _HAL_CUBE_NORM "${_f_abs}")
  endforeach()

  set(_HAL_EXTRA_SOURCES "")
  foreach(_f ${_HAL_ALL_SOURCES})
    get_filename_component(_f_abs "${_f}" ABSOLUTE)

    # *_template.c 一律不要：msp_template 会和 Core/Src/stm32l4xx_hal_msp.c 冲突
    if(_f_abs MATCHES "_template\\.c$")
      continue()
    endif()

    list(FIND _HAL_CUBE_NORM "${_f_abs}" _hit)
    if(_hit EQUAL -1)
      list(APPEND _HAL_EXTRA_SOURCES "${_f_abs}")
    endif()
  endforeach()

  if(_HAL_EXTRA_SOURCES)
    target_sources(${CMAKE_PROJECT_NAME} PRIVATE ${_HAL_EXTRA_SOURCES})
    list(LENGTH _HAL_EXTRA_SOURCES _n)
    message(STATUS "HAL: CubeMX 之外自动补充 ${_n} 个驱动源文件")
  endif()

else()

  # 手动模式：按需在此补充 CubeMX 清单之外的 HAL 驱动
  # target_sources(${CMAKE_PROJECT_NAME} PRIVATE
  #     ${CMAKE_CURRENT_SOURCE_DIR}/Drivers/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_example.c
  # )

endif()

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
    ${CMAKE_CURRENT_SOURCE_DIR}/BSP
    ${CMAKE_CURRENT_SOURCE_DIR}/APP
    ${CMAKE_CURRENT_SOURCE_DIR}/APP/Inc
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)
