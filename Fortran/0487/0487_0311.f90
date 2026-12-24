module m1
  type zzz
    integer::i(4)
     contains
      final:: f
   end type
   integer::xpno
contains
 subroutine f(d)
  type(zzz)::d(:)
    if( size(d)==2 ) then
!$omp atomic
      xpno=xpno+1
!$omp end atomic
    endif
 end
end
module mm1
  use omp_lib
  type ty
     integer::k=1
     contains
      final:: mm1f
   end type
contains
 subroutine mm1f(d)
  type(ty)::d
     write(171931,*)d
 end
end
use m1
use mm1
      type(ty)            :: var
      type(zzz),allocatable:: zz(:)
      xpno=0
      allocate(zz(2))
      call s(k)
!$omp parallel do lastprivate(zz)
      do i=1,k
        zz%i(i)=100
      enddo
!$omp end parallel do 
        if (   (zz(1)%i(1)/=100)) print *,102,zz%i(1)
        if (   (zz(2)%i(1)/=100)) print *,103,zz%i(1)
  !!!    if( xpno/=1 .and. xpno/=0) print *,'NG:xpno=',xpno

 call omp_set_num_threads(2)

!$omp parallel firstprivate(var)
   if (var%k/=1) print *,1001,omp_get_thread_num()

   var=ty(2)
   if (var%k/=2) print *,1002,omp_get_thread_num()
!$omp end parallel
 if (var%k/=1) print *,1003,var%k
rewind 171931
read(171931,*) n
if (n/=1) print *,17193001
read(171931,*) n
if (n/=1) print *,17193002
read(171931,*,end=101) n
print *,'error-3'
101 continue
      print *,'pass'
end
 subroutine s(k)
k=1
end
