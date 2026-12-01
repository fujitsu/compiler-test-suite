llvm_singlesource_fujitsu(PREFIX "Fujitsu-Fortran-")
llvm_set_own_fortran_module_directory()
set_property(SOURCE 0280_0028.f90 APPEND PROPERTY COMPILE_OPTIONS "-fcomplex-arithmetic=full")
set_property(TARGET Fujitsu-Fortran-0280_0028 APPEND PROPERTY LINK_OPTIONS "-fcomplex-arithmetic=full")

