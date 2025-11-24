
project(neBEM VERSION 1.9.09 LANGUAGES CXX)

if(GARFIELD_WITH_GSL OR (GARFIELD_CXX_STANDARD LESS 17))
  unset(GARFIELD_WITH_GSL)
  unset(GARFIELD_WITH_GSL CACHE)
  option(GARFIELD_WITH_GSL "Build Garfield++ with GSL (useless if C++>=17)" ON)
  find_package(GSL REQUIRED)
endif()

find_package(OpenMP) # Just to be independent for the future

set(nebem_sources
  ComputeProperties.c
  Isles.c
  luc.c
  neBEM.c
  neBEMInterface.c
  nrutil.c
  ReTriM.c
  svdcmp.c
  Vector.c)

add_library(neBEM SHARED ${nebem_sources})
set_source_files_properties(${nebem_sources} PROPERTIES LANGUAGE CXX)
target_include_directories(neBEM PUBLIC $<INSTALL_INTERFACE:include> $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>)
set_target_properties(neBEM PROPERTIES CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF CXX_STANDARD ${GARFIELD_CXX_STANDARD})
target_link_libraries(neBEM PRIVATE $<$<BOOL:${GARFIELD_WITH_GSL}>:GSL::gsl>
                                    $<$<BOOL:${OpenMP_CXX_FOUND}>:OpenMP::OpenMP_CXX>
)
target_compile_options(neBEM PRIVATE
  $<$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:GNU>>:
      -Wall
      -Wextra
      -pedantic
      -Wfatal-errors
      -Wno-missing-braces
      -Wshadow
      >
      $<$<CXX_COMPILER_ID:MSVC>:/W3>)
target_compile_definitions(neBEM PRIVATE $<$<NOT:$<BOOL:${GARFIELD_WITH_GSL}>>:WITHOUT_GSL>)
add_library(neBEM::neBEM ALIAS neBEM)

install(TARGETS neBEM
        EXPORT neBEMTargets
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(EXPORT neBEMTargets
        FILE neBEMTargets.cmake
        NAMESPACE neBEM::
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/neBEM")

configure_package_config_file("${CMAKE_CURRENT_SOURCE_DIR}/cmake/neBEMConfig.cmake.in" "${CMAKE_CURRENT_BINARY_DIR}/generated/neBEMConfig.cmake" INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/neBEM")
write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/generated/neBEMConfigVersion.cmake" VERSION "${PROJECT_VERSION}" COMPATIBILITY SameMinorVersion)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/generated/neBEMConfig.cmake" "${CMAKE_CURRENT_BINARY_DIR}/generated/neBEMConfigVersion.cmake" DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/neBEM")
