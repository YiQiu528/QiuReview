
ORG 0000H
LJMP MAIN

ORG 0030H

MAIN:
    MOV R0, #40H
    MOV R1, #41H
    MOV A, R0
    MOV 30H, A
    MOV 20H, 30H
    MOV A, #30H
    MOV @R0, A
    MOV A, 30H
    MOV R7, A
    MOV A, @R0
    MOV R7, A
    MOV DPTR, #0A702H
    MOV 30H, R7
    MOV 20H, @R0
    MOV 21H, #10H
    MOV @R0, 21H
    MOV @R1, #01H

    SJMP $
END
