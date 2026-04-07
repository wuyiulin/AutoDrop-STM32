cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# 使用 ARM 編譯器
set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)
set(CMAKE_CXX_COMPILER arm-none-eabi-g++)

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME F103C8T6)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
set(CMAKE_TRY_COMPILE_TARGET_TYPE "STATIC_LIBRARY")
project(${CMAKE_PROJECT_NAME} C ASM)
set(CPU_FLAGS -mcpu=cortex-m3 -mthumb -mfloat-abi=soft)
add_compile_options(${CPU_FLAGS})
add_link_options(${CPU_FLAGS})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
	Core/Src/main.c
	Core/Src/lcd2004.c
	Core/Src/marquee.c
    Core/Src/button.c
    Core/Src/adc.c
    Core/Src/iwdg.c
    # Add user sources here
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
	Core/Inc
    # Add user defined include paths
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# 新增連結器設定
set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/STM32F103XX_FLASH.ld)

target_link_options(${CMAKE_PROJECT_NAME} PRIVATE
    -T "${LINKER_SCRIPT}"
    -Wl,--gc-sections
    --specs=nano.specs
    --specs=nosys.specs
    -Wl,-Map=${CMAKE_PROJECT_NAME}.map
)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)


add_custom_target(flash
    COMMAND openocd -f interface/stlink.cfg 
            -c "transport select hla_swd" 
            -c "set CPUTAPID 0" 
            -f target/stm32f1x.cfg 
            -c "adapter speed 1000" 
            -c "init" 
            -c "halt" 
            -c "flash write_image erase F103C8T6.bin 0x08000000" 
            -c "verify_image F103C8T6.bin" 
            -c "reset run" 
            -c "exit"
    DEPENDS F103C8T6.bin
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "正在燒錄國產 STM32 (使用 CPUTAPID 0)..."
)
