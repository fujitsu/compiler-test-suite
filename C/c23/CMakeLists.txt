set(c23_sources
    evaluation_formats.c
    harmonizing_static_assert_with_c.c
)

foreach(src ${c23_sources})
  set_property(SOURCE ${src}
               APPEND PROPERTY COMPILE_OPTIONS "-std=c23" "-Wall" "-Wextra")
endforeach()

set(Source ${c23_sources})

# Do not look for reference output files.
set(NO_REFERENCE_OUTPUT 1)

llvm_singlesource_fujitsu(PREFIX "Fujitsu-C-")
