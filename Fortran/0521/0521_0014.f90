i3=1
a=1
b=1
!$omp  parallel
!$omp  sections
i3=2
!$omp  simd collapse(2)
 do i1=1,3
 do i2=1,3
 do i3=1,3
 do i4=1,3
 do i5=1,3
 b = b + a
 enddo
 enddo
 enddo
 enddo
 enddo
!$omp endsimd
if( i2 .ne. 4) print *,'ng3',i2
!$omp  endsections
!$omp  endparallel
if( i3 .ne. 1) print *,'ng4',i3
print *,"pass"
end

