integer,save:: a=1, i=1,i2=1,i3=1, b=1
!$omp parallel 
!$omp  simd   collapse(2)
 do i=1,10
 do i2=1,10
 do i3=1,10
 b = b + a
 enddo
 enddo
 enddo
if ( i/=11 .or. i2/=11) print *,"NG",i1,i2
!$omp endparallel
if ( i/=11) then
   print  *,"NG01",i1
else if (i3/=1) then
   print *,"NG02",i3
else                   
   print *,"pass"
end if
end
