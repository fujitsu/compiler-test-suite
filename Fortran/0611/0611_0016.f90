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

TYPE t3
  TYPE(t2),ALLOCATABLE:: v21(:),v22(:)
END TYPE
END MODULE
 


PROGRAM MAIN
USE m2
CALL s1
print *,'pass'
CONTAINS
SUBROUTINE s1
  TYPE(t3)::obj
  ALLOCATE(obj%v21(2),obj%v22(2))
  obj%v21(1)%x21=11
  obj%v21(2)%x21=12
  ALLOCATE(obj%v21(1)%x22%x11(2,1,3))
  ALLOCATE(obj%v21(2)%x22%x11(2,1,3))
  obj%v21(1)%x22%x11(1,1,1)=1
  obj%v21(1)%x22%x11(1,1,2)=2
  obj%v21(1)%x22%x11(1,1,3)=3
  obj%v21(1)%x22%x11(2,1,1)=4
  obj%v21(1)%x22%x11(2,1,2)=5
  obj%v21(1)%x22%x11(2,1,3)=6
  obj%v21(2)%x22%x11(1,1,1)=10
  obj%v21(2)%x22%x11(1,1,2)=20
  obj%v21(2)%x22%x11(1,1,3)=30
  obj%v21(2)%x22%x11(2,1,1)=40
  obj%v21(2)%x22%x11(2,1,2)=50
  obj%v21(2)%x22%x11(2,1,3)=60
  obj%v22(1)=obj%v21(1)
  obj%v22(2)=obj%v21(2)
  IF (obj%v22(2)%x21 /=   12)PRINT *,'NG  1/3'
  IF (obj%v22(1)%x22%x11(1,1,3) /=   103)PRINT *,'NG  2/3'
  IF (obj%v22(2)%x22%x11(1,1,3) /=   130)PRINT *,'NG  3/3'
END SUBROUTINE
END
