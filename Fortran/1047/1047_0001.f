      program main
      integer,external :: OMP_GET_THREAD_NUM
      integer(8):: addr

      write(910210,"(z16.16)") loc(i)
!$omp parallel
      i = 555
!$omp do lastprivate(i)
      do i = 1,2
      end do

!$omp single
      rewind 910210
      read(  910210,'(z16.16)') addr
      if (addr/=loc(i)) 
     1   print "('NOT SHARED ',z16.16,' ', z16.16)",addr,loc(i)
!$omp endsingle
!$omp end parallel
      print *,"OK"

      end
