section .data
var1 dq 255.0
var2 dq 0.5 ;this is similar to the typical round up
section .text
bits 64
default rel 

global asmSumOfArray
	
asmSumOfArray: 
	xorpd xmm1,xmm1
	xorpd xmm0,xmm0
	xor rax,rax
	  
	imul r9, r8

	xor r8, r8

	movsd xmm1, [var1] ;this is the 255.0
	movsd xmm2, [var2] ;this is the 0.5
LOOP: 
	cmp rax, r9 ;this is to check if i < size
	jge FINISH

	movsd xmm0, [rcx + rax * 8] ;get the value

	mulsd xmm0, xmm1 ;multiply 255
	addsd xmm0, xmm2 ;if i used the cvtss.. it's either truncate or round to even 
	; from ryan: i'll just keep this as is. 
	; the example on canvas doesn't seem to match any rounding method 
	
	cvttsd2si r8d, xmm0 ;since I added 0.5, just truncate it to do typical rounding
	mov  [rdx + rax], r8b

	INC rax
	jmp LOOP

FINISH:
	ret