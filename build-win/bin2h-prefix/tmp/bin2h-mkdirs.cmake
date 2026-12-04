# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "/Users/hakosh/Downloads/sonic-source-only 2/github/bin2h")
  file(MAKE_DIRECTORY "/Users/hakosh/Downloads/sonic-source-only 2/github/bin2h")
endif()
file(MAKE_DIRECTORY
  "/Users/hakosh/Downloads/sonic-source-only 2/github/build-win/bin2h-prefix/src/bin2h-build"
  "/Users/hakosh/Downloads/sonic-source-only 2/github/build-win/bin2h-prefix"
  "/Users/hakosh/Downloads/sonic-source-only 2/github/build-win/bin2h-prefix/tmp"
  "/Users/hakosh/Downloads/sonic-source-only 2/github/build-win/bin2h-prefix/src/bin2h-stamp"
  "/Users/hakosh/Downloads/sonic-source-only 2/github/build-win/bin2h-prefix/src"
  "/Users/hakosh/Downloads/sonic-source-only 2/github/build-win/bin2h-prefix/src/bin2h-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/Users/hakosh/Downloads/sonic-source-only 2/github/build-win/bin2h-prefix/src/bin2h-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/Users/hakosh/Downloads/sonic-source-only 2/github/build-win/bin2h-prefix/src/bin2h-stamp${cfgdir}") # cfgdir has leading slash
endif()
