ORG 0000H
LJMP Main

ORG 00F0H
Main:    MOV SP, #60H
         MOV TMOD, #20H
         MOV TH1, #0FDH
         MOV TL1, #0FDH
         MOV SCON, #50H
         MOV PCON, #00H
         SETB TR1
Mainloop:MOV SBUF, #55H
SENDWT:  JBC TI, Mainloop
         AJMP SENDWT
END