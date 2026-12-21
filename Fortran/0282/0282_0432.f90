module munit
integer,parameter::unit=568912
end
Program Main

real,dimension(2,3,2,1)::a
real,parameter, dimension (2,3,2,1) :: b = reshape((/0.0,-30.0,-100.0,-50.0,4.0,5.0,8.0,-11.0, &
                                   6.0,-3.0,2.0,-400.0/), (/2,3,2,1/))

real,dimension(3,2,1) :: d

real,parameter,dimension(3,2,1) :: c = product(b,dim =1)

integer,parameter::p = kind(product(b,dim =1))

a = reshape((/0.0,-30.0,-100.0,-50.0,4.0,5.0,8.0,-11.0,6.0,-3.0,2.0,-400.0/), (/2,3,2,1/))

d = product(a, dim =1)


do i = 1,3
do j = 1,2
do k = 1,1

if (c(i,j,k).ne.d(i,j,k)) then

print*, '??? (Error: R->R) ???'

else

endif

enddo

enddo

enddo

call chk2(c,d)
call chk3

call check(p, kind(product(a,dim =1)))
print *,'pass'
end


subroutine check(x, y)
integer x, y
if (x.ne.y) then
print*, '??? (KIND Error:) ???'
endif
end subroutine

subroutine chk2(c,d)
use munit
real,dimension(3,2,1) :: c,d
character(10) r1,r2
do i = 1,3
do j = 1,2
do k = 1,1
write(unit,*)  c(i,j,k)
write(unit+1,*) d(i,j,k)
end do
end do
end do
rewind unit
rewind unit+1
do i = 1,3
do j = 1,2
do k = 1,1
read( unit,'(a)') r1
read( unit+1,'(a)') r2
if (r1/=r2) then
   print *,'error in chk2:',i,j,k
   print *,'r1:',r1
   print *,'r2:',r2
endif
end do
end do
end do
end

subroutine chk3
use IEEE_ARITHMETIC
use munit
real,parameter, dimension (2,1) :: b = reshape((/0.0,-30.0/), (/2,1/))
real,dimension(2,1)::a
real,dimension(2,1) :: d(1)

real,parameter :: c(1) = product(b,dim =1)
real,parameter :: cc =b(1,1)*b(2,1)
integer::mm
mm=unit+2

if (.not.IEEE_SUPPORT_DATATYPE(cc)) then
  stop 'not support IEEE_SUPPORT_DATATYPE'
end if
a = b

d = product(a, dim =1)

write(mm, "('product in const exp: ',z8.8)") c(1)
if (IEEE_CLASS(c(1)) /= IEEE_NEGATIVE_ZERO) then
   print "('Error product in const exp: ',z8.8)", c(1)
end if

write(mm, "('product in exec  exp: ',z8.8)") d(1)
if (IEEE_CLASS(d(1)) /= IEEE_NEGATIVE_ZERO) then
   print "('Error product in exec  exp: ',z8.8)", d(1)
end if

write(mm, "('mult-op in const exp: ',z8.8)") cc
if (IEEE_CLASS(cc)   /= IEEE_NEGATIVE_ZERO) then
   print "('Error mult-op in const exp: ',z8.8)", cc
end if

call chk3sub(b)
end

subroutine chk3sub(b)
use IEEE_ARITHMETIC
use munit
real::b(*)
integer::mm
mm=unit+2
write(mm, "('mult-op in exec  exp: ',z8.8)") b(1)*b(2)
if (IEEE_CLASS(b(1)*b(2)) /= IEEE_NEGATIVE_ZERO) then
   print "('Error mult-op in exec  exp: ',z8.8)", b(1)*b(2)
end if
end
