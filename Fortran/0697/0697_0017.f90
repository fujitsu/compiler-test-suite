call s()
call s([1])
print *,'pass'
contains
subroutine s(a)
integer,dimension(:),optional::a
if(present(a)) then
    if(sizeof(a)/=4) print *,'err'
endif
end subroutine s
end
