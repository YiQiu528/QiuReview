ORG 0000H
LJMP Main

ORG 00F0H
Main:   MOV SP, #60H
        MOV TMOD, #20H
        MOV TH1, #0FDH
        MOV TL1, #0FDH
        MOV SCON, #50H
        MOV PCON, #00H
        SETB TR1
REC:    JBC RI, SENDWT
        AJMP REC
SENDWT: MOV A, SBUF
        CLR RI
        CJNE A, #55H, REC
        MOV SBUF, #41H
        AJMP $
END