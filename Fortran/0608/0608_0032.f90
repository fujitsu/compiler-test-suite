MODULE mod1
IMPLICIT NONE
integer,parameter::unit=1060060
TYPE ty
  INTEGER :: ii=1
  CONTAINS
    FINAL::destructor
    FINAL::destructor1
    FINAL::destructor2
END TYPE

CONTAINS
impure ELEMENTAL SUBROUTINE destructor1(dmy)
  TYPE(ty),INTENT(INOUT)::dmy
   write(unit,*)'elemental called'
   write(unit,*)dmy
  dmy%ii=300
END SUBROUTINE

SUBROUTINE destructor(dmy)
  TYPE(ty),INTENT(INOUT)::dmy(:,:,:)
 write(unit,*)'Final called'
  write(unit,*) dmy(1,1,1)%ii,dmy(2,1,1)%ii
END SUBROUTINE
SUBROUTINE destructor2(dmy)
  TYPE(ty),INTENT(INOUT)::dmy(:)
 write(unit,*)'Final2 called'
  write(unit,*) dmy(1)%ii,dmy(2)%ii
END SUBROUTINE
END MODULE 



PROGRAM MAIN
USE mod1
IMPLICIT NONE
TYPE(ty),ALLOCATABLE :: ty_obj1(:,:,:)
open(unit,delim='quote')
ALLOCATE(ty_obj1(2,2,2))
ty_obj1%ii=0
ty_obj1(1,1,1)%ii=98
ty_obj1(2,1,1)%ii=99
DEALLOCATE(ty_obj1)
CALL sub(ty_obj1)
call chk
print *,'pass'
CONTAINS
SUBROUTINE sub(dmy)
  TYPE(ty),ALLOCATABLE :: dmy(:,:,:)
  TYPE(ty) :: ty_obj2
  INTEGER::v(2:3)=(/6,7/)
  ty_obj2%ii=10
  ALLOCATE(dmy(2,1,8),SOURCE=ty_obj2)
  dmy(2,1,6)%ii=30
  dmy(2,1,7)%ii=40
  dmy(2,1,v)=ty_obj2
  IF(dmy(2,1,6)%ii .NE. 10) print*,201
  DEALLOCATE(dmy)
END SUBROUTINE
END
subroutine chk
use mod1
character(100)::c
integer::d(2)
rewind (unit)
read(unit,*) c
if (c/='Final called') print *,690202
read(unit,*    ) d
if (any(d/=[98,99])) print *,690203
read(unit,*) c
if (c/='Final2 called') print *,690212
read(unit,*    ) d
if (any(d/=[30,40])) print *,690213
read(unit,*) c
if (c/='Final called') print *,690222
read(unit,*    ) d
if (any(d/=10)) print *,690223
read(unit,*) c
if (c/='elemental called') print *,690222
read(unit,*    ) d(1)
if (   (d(1)/=10)) print *,690223
end
