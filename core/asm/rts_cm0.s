

                AREA    RTS_SAVE_SP, NOINIT, READWRITE, ALIGN=3
rts_SaveSP      SPACE   4

                AREA    |.text|, CODE, READONLY

                                EXPORT rts_entry
                                EXPORT rts_exit
                                EXPORT rts_move_regs
;                                EXTERN rts_SaveSP
;--------------------------------------------------
rts_entry       PROC
;                                cpsid i

                                ldr     R1, =rts_SaveSP
                                mrs R3,PSR

;                                cpsie i
                                

                                push {LR}
                                push {R3-R7}

                                mov R3,R8
                                mov R4,R9
                                mov R5,R10
                                mov R6,R11
                                mov R7,R12

                                push {R3-R7}

                                mov R3,SP
                                str R3,[R1]


;                                cpsid i

                                ldr R3,[R0]
                                mov SP,R3

;                                cpsie i

                                pop {R3-R7}

                                mov R8,R3
                                mov R9,R4
                                mov R10,R5
                                mov R11,R6
                                mov R12,R7

                                pop {R3-R7}


                                msr PSR,R3
 ;                               cpsie i
                                pop {PC}
                ENDP
;--------------------------------------------------
rts_exit        PROC
  ;                              cpsid i

                                ldr     R1, =rts_SaveSP
                                mrs R3,PSR

;                                cpsie i

                                push {LR}
                                push {R3-R7}

                                mov R3,R8
                                mov R4,R9
                                mov R5,R10
                                mov R6,R11
                                mov R7,R12

                                push {R3-R7}

                                mov R3,SP
                                str R3,[R0]

;                                cpsid i

                                ldr R3,[R1]
                                mov SP,R3
                                
;                                cpsie i

                                pop {R3-R7}

                                mov R8,R3
                                mov R9,R4
                                mov R10,R5
                                mov R11,R6
                                mov R12,R7

                                pop {R3-R7}

                                msr PSR,R3

;                                cpsie i

                                pop {PC}
                ENDP
;--------------------------------------------------
; R0 = pointer to task
; R1 = pointer to end of sstack
rts_move_regs   PROC
;                  cpsid i

                  subs R1,R1,#4
                  str R0,[R1]

                  mrs R3,PSR

                  subs R1,R1,#4
                  str R3,[R1]

;                  cpsie i

                  bx LR

                ENDP
;--------------------------------------------------
                DCW 0xFFFF
                END

