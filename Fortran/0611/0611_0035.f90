MODULE m1
TYPE t1
  INTEGER,POINTER:: x11(:,:,:)=>null()
  CONTAINS
    PROCEDURE:: t_prc=>prc
    GENERIC:: ASSIGNMENT(=) => t_prc
END TYPE
CONTAINS
SUBROUTINE   prc(x,y)
  CLASS(t1),INTENT(OUT)::x
  CLASS(t1),INTENT(IN)::y
  if (.not.associated(x%x11)) then
    allocate(x%x11,mold=y%x11)
  endif
  x%x11 = y%x11+100
END SUBROUTINE
END MODULE



MODULE m2
USE m1
TYPE t2
  INTEGER:: x21
  TYPE(t1):: x22
END TYPE
END MODULE
 


PROGRAM MAIN
USE m2
TYPE(t2),ALLOCATABLE:: v21(:,:),v22(:,:)
ALLOCATE(v21(2,2),v22(2,2))
v21(1,1)%x21=11
v21(2,1)%x21=12
v21(1,2)%x21=13
v21(2,2)%x21=14
ALLOCATE(v21(1,1)%x22%x11(2,1,3))
ALLOCATE(v21(2,1)%x22%x11(2,1,3))
v21(1,1)%x22%x11(1,1,1)=1
v21(1,1)%x22%x11(1,1,2)=2
v21(1,1)%x22%x11(1,1,3)=3
v21(1,1)%x22%x11(2,1,1)=4
v21(1,1)%x22%x11(2,1,2)=5
v21(1,1)%x22%x11(2,1,3)=6
v21(2,1)%x22%x11(1,1,1)=10
v21(2,1)%x22%x11(1,1,2)=20
v21(2,1)%x22%x11(1,1,3)=30
v21(2,1)%x22%x11(2,1,1)=40
v21(2,1)%x22%x11(2,1,2)=50
v21(2,1)%x22%x11(2,1,3)=60
CALL s1(v21,v22)
IF (v22(2,1)%x21 .NE. 12)PRINT *,'NG  1'
IF (v22(1,1)%x22%x11(1,1,3) .NE. 103)PRINT *,'NG  2'
IF (v22(2,1)%x22%x11(1,1,3) .NE. 130)PRINT *,'NG  3'
print *,'pass'
CONTAINS
SUBROUTINE s1(dmy1,dmy2)
  TYPE(t2):: dmy1(*),dmy2(*)
  dmy2(1)=dmy1(1)
  dmy2(2)=dmy1(2)
END SUBROUTINE
END
