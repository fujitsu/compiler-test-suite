set(openmp_tests
  0136_0008
  0136_0016
  0136_0061
)
llvm_singlesource_fujitsu(PREFIX "Fujitsu-Fortran-")
llvm_set_own_fortran_module_directory()
set_property(SOURCE 0136_0058.f90 APPEND PROPERTY COMPILE_OPTIONS "-fhonor-nans")
set_property(TARGET Fujitsu-Fortran-0136_0058 APPEND PROPERTY LINK_OPTIONS "-fhonor-nans")
set_property(SOURCE 0136_0059.f90 APPEND PROPERTY COMPILE_OPTIONS "-fhonor-nans")
set_property(TARGET Fujitsu-Fortran-0136_0059 APPEND PROPERTY LINK_OPTIONS "-fhonor-nans")
set_property(SOURCE 0136_0060.f90 APPEND PROPERTY COMPILE_OPTIONS "-fhonor-nans")
set_property(TARGET Fujitsu-Fortran-0136_0060 APPEND PROPERTY LINK_OPTIONS "-fhonor-nans")
