# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/tushar/pico/hid_kbd/build/_deps/picotool-src"
  "/home/tushar/pico/hid_kbd/build/_deps/picotool-build"
  "/home/tushar/pico/hid_kbd/build/_deps"
  "/home/tushar/pico/hid_kbd/build/picotool/tmp"
  "/home/tushar/pico/hid_kbd/build/picotool/src/picotoolBuild-stamp"
  "/home/tushar/pico/hid_kbd/build/picotool/src"
  "/home/tushar/pico/hid_kbd/build/picotool/src/picotoolBuild-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/tushar/pico/hid_kbd/build/picotool/src/picotoolBuild-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/tushar/pico/hid_kbd/build/picotool/src/picotoolBuild-stamp${cfgdir}") # cfgdir has leading slash
endif()
