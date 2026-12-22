ORG 	0000H	             ；复位入口	 	
AJMP 	MAIN
		ORG 	0003H	             ；中断入口		
AJMP	PINT0
		ORG	    0100H	             ；主程序
MAIN：MOV 	SP,  #40H         ；设栈底
		SETB  	EA	             ；开总允许开关
		SETB  	EX0              ；开/INT0中断
		SETB 	IT0	             ；负跳变触发中断
H：	SJMP	H                ；执行其它任务
		ORG  	0200H	         ；中断服务程序
PINT0：CPL  P2.0	             ；改变LED
		RETI	                     ；返回主程序
        END
