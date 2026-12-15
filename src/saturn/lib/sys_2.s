	.IMPORT		_DAT_06065D60
	.global		_func_06030CA4
	.global		_func_06030CAA
	.global		_func_06030CB0
	.global		_func_06030CB6
	.global		_func_06030CBC
	.global		_func_06030CC2
	.global		_func_06030CC8
	.global		_func_06030CCE
	.global		_func_06030CD4
	.global		_func_06030CDA
	.global		_func_06030CE0
	.global		_func_06030CE6
	.global		_func_06030CEC
	.global		_func_06030CF2
	.global		_func_06030CF8
	.global		_func_06030CFE
	.global		_func_06030D04
	.global		_func_06030D0A
	.global		_func_06030D10
	.global		_func_06030D16
	.global		_func_06030D1C
	.global		_func_06030D22
	.global		_func_06030D28
	.global		_func_06030D2E
	.global		_func_06030D34
	.global		_func_06030D3A
	.global		_func_06030D40
	.global		_func_06030D46
	.global		_func_06030D4C
	.global		_func_06030D52
	.section	.text
	.align	4
_func_06030CA4:
	mov			#0, r0
	bra			.L06030D58
	shll2		r0
_func_06030CAA:
	mov			#1, r0
	bra			.L06030D58
	shll2		r0
_func_06030CB0:
	mov			#2, r0
	bra			.L06030D58
	shll2		r0
_func_06030CB6:
	mov			#3, r0
	bra			.L06030D58
	shll2		r0
_func_06030CBC:
	mov			#4, r0
	bra			.L06030D58
	shll2		r0
_func_06030CC2:
	mov			#5, r0
	bra			.L06030D58
	shll2		r0
_func_06030CC8:
	mov			#6, r0
	bra			.L06030D58
	shll2		r0
_func_06030CCE:
	mov			#7, r0
	bra			.L06030D58
	shll2		r0
_func_06030CD4:
	mov			#8, r0
	bra			.L06030D58
	shll2		r0
_func_06030CDA:
	mov			#9, r0
	bra			.L06030D58
	shll2		r0
_func_06030CE0:
	mov			#10, r0
	bra			.L06030D58
	shll2		r0
_func_06030CE6:
	mov			#11, r0
	bra			.L06030D58
	shll2		r0
_func_06030CEC:
	mov			#12, r0
	bra			.L06030D58
	shll2		r0
_func_06030CF2:
	mov			#13, r0
	bra			.L06030D58
	shll2		r0
_func_06030CF8:
	mov			#16, r0
	bra			.L06030D58
	shll2		r0
_func_06030CFE:
	mov			#17, r0
	bra			.L06030D58
	shll2		r0
_func_06030D04:
	mov			#18, r0
	bra			.L06030D58
	shll2		r0
_func_06030D0A:
	mov			#19, r0
	bra			.L06030D58
	shll2		r0
_func_06030D10:
	mov			#20, r0
	bra			.L06030D58
	shll2		r0
_func_06030D16:
	mov			#21, r0
	bra			.L06030D58
	shll2		r0
_func_06030D1C:
	mov			#22, r0
	bra			.L06030D58
	shll2		r0
_func_06030D22:
	mov			#23, r0
	bra			.L06030D58
	shll2		r0
_func_06030D28:
	mov			#24, r0
	bra			.L06030D58
	shll2		r0
_func_06030D2E:
	mov			#25, r0
	bra			.L06030D58
	shll2		r0
_func_06030D34:
	mov			#26, r0
	bra			.L06030D58
	shll2		r0
_func_06030D3A:
	mov			#27, r0
	bra			.L06030D58
	shll2		r0
_func_06030D40:
	mov			#28, r0
	bra			.L06030D58
	shll2		r0
_func_06030D46:
	mov			#29, r0
	bra			.L06030D58
	shll2		r0
_func_06030D4C:
	mov			#30, r0
	bra			.L06030D58
	shll2		r0
_func_06030D52:
	mov			#31, r0
	bra			.L06030D58
	shll2		r0
.L06030D58:
	mov.l		.Ldat_06030D74,r1
	mov.l		@(r0,r1),r2
	tst			r2, r2
	bt.s		.L06030D6C
	sts.l		macl,@-r15
	sts.l		pr,@-r15
	jsr			@r2
	sts.l		mach,@-r15
	lds.l		@r15+,mach
	lds.l		@r15+,pr
.L06030D6C:
	rts
	lds.l		@r15+,macl
	.align	4
.Ldat_06030D74:
	.long		_DAT_06065D60

