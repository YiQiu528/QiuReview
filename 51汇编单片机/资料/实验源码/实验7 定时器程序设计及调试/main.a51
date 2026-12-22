        ORG  0000H
        LJMP MAIN

        ORG  000BH
        LJMP CTC0

        ORG  0030H
MAIN:   MOV  SP, #60H
        MOV  TMOD, #01H
        MOV  TL0, #0B0H
        MOV  TH0, #3CH
        MOV  R0, #00H
        MOV  R1, #20
        SETB TR0
        SETB ET0
        SETB EA
        SJMP $

CTC0:   CLR  TR0
        MOV  TL0, #0B0H
        MOV  TH0, #3CH
        SETB TR0
        DJNZ R1, EXIT
        MOV  R1, #20
        MOV  DPTR, #TABLE
        MOV  A, R0
        MOVC A, @A+DPTR
        CPL  A
        MOV  P2, A
        INC  R0
        CJNE R0, #08H, EXIT
        MOV  R0, #00H

EXIT:   RETI
TABLE:  DB   01H, 02H, 04H, 08H
        DB   10H, 20H, 40H, 80H
        END        ORG  0000H
        LJMP MAIN

        ORG  001BH
        LJMP CTC1

        ORG  0030H
MAIN:   MOV  SP, #60H
        MOV  TMOD, #10H
        MOV  TL1, #0C0H
        MOV  TH1, #63H
        MOV  R0, #00H
        MOV  R1, #15
        SETB TR1
        SETB ET1
        SETB EA
        SJMP $

CTC1:   CLR  TR1
        MOV  TL1, #0C0H
        MOV  TH1, #63H
        SETB TR1
        DJNZ R1, EXIT
        MOV  R1, #15
        MOV  DPTR, #TABLE
        MOV  A, R0
        MOVC A, @A+DPTR
        CPL  A
        MOV  P2, A
        INC  R0
        CJNE R0, #08H, EXIT
        MOV  R0, #00H

EXIT:   RETI
TABLE:  DB   01H, 02H, 04H, 08H
        DB   10H, 20H, 40H, 80H
        END