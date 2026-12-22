ORG 0000H
LJMP MAIN
ORG 0030H

MAIN:
    MOV A, #35H
    MOV R0, #50H
    MOV 50H, #55H
    MOV 30H, #78H
    ANL A, R0
    ORL A, R0
    CPL A
    ANL A, #9AH
    ORL A, 30H
    XRL 30H, A
    RL A
    ANL 30H, #0F0H
    XRL A, @R0
    SJMP $

END