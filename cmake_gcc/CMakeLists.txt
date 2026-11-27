# Define minimal required version of CMake.
cmake_minimum_required(VERSION "3.25")

# Project definition
project(matter_thread_soc_thermostat_series_2_internal_freertos)

include(ExternalProject)

ExternalProject_Add(matter_thread_soc_thermostat_freertos
  SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR}/../matter_thread_soc_thermostat_freertos/cmake_gcc
  BINARY_DIR ${CMAKE_CURRENT_LIST_DIR}/../matter_thread_soc_thermostat_freertos/cmake_gcc/build
  CMAKE_ARGS --preset project
  BUILD_COMMAND ${CMAKE_COMMAND} --build . --config $<CONFIG>
  INSTALL_COMMAND ""
  BUILD_ALWAYS true
  USES_TERMINAL_BUILD 1
  WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/../matter_thread_soc_thermostat_freertos/cmake_gcc
)
ExternalProject_Add(matter_bootloader_internal_series_2
  SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR}/../matter_bootloader_internal_series_2/cmake_gcc
  BINARY_DIR ${CMAKE_CURRENT_LIST_DIR}/../matter_bootloader_internal_series_2/cmake_gcc/build
  CMAKE_ARGS --preset project
  BUILD_COMMAND ${CMAKE_COMMAND} --build . --config $<CONFIG>
  INSTALL_COMMAND ""
  BUILD_ALWAYS true
  USES_TERMINAL_BUILD 1
  WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/../matter_bootloader_internal_series_2/cmake_gcc
)

ExternalProject_Add_StepDependencies(matter_bootloader_internal_series_2 build matter_thread_soc_thermostat_freertos)


set(post_build_command ${POST_BUILD_EXE} postbuild "./matter_thread_soc_thermostat_series_2_internal_freertos.slpb")


add_custom_target(postbuild ALL
    WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/..
    COMMAND ${post_build_command}
)

add_dependencies(postbuild matter_thread_soc_thermostat_freertos matter_bootloader_internal_series_2)

# BEGIN_SIMPLICITY_STUDIO_METADATA=eJy9U1Fr2zAQ/ivGlNE+zEq7t8xrGc0eDHYz5gQ2MAhZviTaZJ2nU+rC2H/vtanjjrUp9KFvutP33fed7vQnLrPia55dZosfslwsZ9lclvN8ucjmV7KYz77k8TROL25aG12DJ4PuUxWfJpMqjsBpbIxbc+JzeZllVXxxXrm0KNFuAwMpYpaj6Q0ZhmxC6KZC9H2f9B8S9GtxNpmciu9FXuoNtOq9cRSU08CVmTF1eKVaoE5p2AFy1Crs9B/VImNVTYnGVhCJQToBjZ4rsZ8oSukhex9xPKAKbLYWvsEKPPcCFJmGi5PVSY/+17100qigqljsqbNiBivjzB3/efwDnAkdUqi3xjZlgG6f5osxeXTM7lvlGvAn0R4fvfu9xfDx6HhwfyJaFQJ4GTYeVCMJNR/Bt8xQQRJ4AyTPpHEMcsrKlQfwASkh29W7aqn430sqnvaYdh5/gg6R4zlwnwfVBy0enh3nJJbsikTtPTberEUD1/LuqV7byWHe6EG81ESNGCwqfvFRZJB9mxYOO9jvm/hn4XbrLB7tcyrG78Zh/PcW0V1h1Q===END_SIMPLICITY_STUDIO_METADATA