# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "/Users/brrodrig/dev_work/matter_thread_soc_thermostat_series_2_internal_freertos/cmake_gcc/../matter_thread_soc_thermostat_freertos/cmake_gcc")
  file(MAKE_DIRECTORY "/Users/brrodrig/dev_work/matter_thread_soc_thermostat_series_2_internal_freertos/cmake_gcc/../matter_thread_soc_thermostat_freertos/cmake_gcc")
endif()
file(MAKE_DIRECTORY
  "/Users/brrodrig/dev_work/matter_thread_soc_thermostat_series_2_internal_freertos/cmake_gcc/../matter_thread_soc_thermostat_freertos/cmake_gcc/build"
  "/Users/brrodrig/dev_work/matter_thread_soc_thermostat_series_2_internal_freertos/cmake_gcc/build/matter_thread_soc_thermostat_freertos-prefix"
  "/Users/brrodrig/dev_work/matter_thread_soc_thermostat_series_2_internal_freertos/cmake_gcc/build/matter_thread_soc_thermostat_freertos-prefix/tmp"
  "/Users/brrodrig/dev_work/matter_thread_soc_thermostat_series_2_internal_freertos/cmake_gcc/build/matter_thread_soc_thermostat_freertos-prefix/src/matter_thread_soc_thermostat_freertos-stamp"
  "/Users/brrodrig/dev_work/matter_thread_soc_thermostat_series_2_internal_freertos/cmake_gcc/build/matter_thread_soc_thermostat_freertos-prefix/src"
  "/Users/brrodrig/dev_work/matter_thread_soc_thermostat_series_2_internal_freertos/cmake_gcc/build/matter_thread_soc_thermostat_freertos-prefix/src/matter_thread_soc_thermostat_freertos-stamp"
)

set(configSubDirs base)
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/Users/brrodrig/dev_work/matter_thread_soc_thermostat_series_2_internal_freertos/cmake_gcc/build/matter_thread_soc_thermostat_freertos-prefix/src/matter_thread_soc_thermostat_freertos-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/Users/brrodrig/dev_work/matter_thread_soc_thermostat_series_2_internal_freertos/cmake_gcc/build/matter_thread_soc_thermostat_freertos-prefix/src/matter_thread_soc_thermostat_freertos-stamp${cfgdir}") # cfgdir has leading slash
endif()
