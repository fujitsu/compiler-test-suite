set(openmp_tests
  0394_0035
)
llvm_singlesource_compile_only_file(0394_0019.f90 PREFIX "Fujitsu-Fortran-")
llvm_singlesource_compile_only_file(0394_0020.f90 PREFIX "Fujitsu-Fortran-")
llvm_singlesource_compile_only_file(0394_0021.f90 PREFIX "Fujitsu-Fortran-")
llvm_singlesource_compile_only_file(0394_0023.f90 PREFIX "Fujitsu-Fortran-")
llvm_singlesource_compile_only_file(0394_0024.f90 PREFIX "Fujitsu-Fortran-")
llvm_singlesource_compile_only_file(0394_0025.f90 PREFIX "Fujitsu-Fortran-")
llvm_singlesource_compile_only_file(0394_0026.f90 PREFIX "Fujitsu-Fortran-")
llvm_singlesource_compile_only_file(0394_0028.f90 PREFIX "Fujitsu-Fortran-")
llvm_singlesource_fujitsu(PREFIX "Fujitsu-Fortran-")
llvm_set_own_fortran_module_directory()
