# cmake version
cmake_minimum_required(VERSION 3.13)

# include the sdk.cmake file
include(pico_sdk_import.cmake)

# give the project a name (anything you want)
project(SAR_ADC C CXX ASM)

# initialize the sdk
pico_sdk_init()

add_executable(SAR_ADC)

pico_enable_stdio_usb(SAR_ADC 1)
pico_enable_stdio_uart(SAR_ADC 0)

# must match with executable name and source file names
target_sources(SAR_ADC PRIVATE sar_adc.c)

# must match with executable name
target_link_libraries(SAR_ADC PRIVATE pico_stdio pico_stdlib pico_bootsel_via_double_reset)

# must match with executable name
pico_add_extra_outputs(SAR_ADC)