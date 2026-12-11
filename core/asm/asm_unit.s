 ;-------------------------------------------
 ; F0
 ;-------------------------------------------
 IF :DEF:STM32F030x6 :LOR: \
    :DEF:STM32F030x8 :LOR: \
    :DEF:STM32F031x6 :LOR: \
    :DEF:STM32F038xx :LOR: \
    :DEF:STM32F042x6 :LOR: \
    :DEF:STM32F048xx :LOR: \
    :DEF:STM32F051x8 :LOR: \
    :DEF:STM32F058xx :LOR: \
    :DEF:STM32F070x6 :LOR: \
    :DEF:STM32F070xB :LOR: \
    :DEF:STM32F071xB :LOR: \
    :DEF:STM32F072xB :LOR: \
    :DEF:STM32F078xx :LOR: \
    :DEF:STM32F091xC :LOR: \
    :DEF:STM32F098xx :LOR: \
    :DEF:STM32F030xC

    INCLUDE f0\asm_f0.s
    INCLUDE rts_cm0.s
 ENDIF
 ;-------------------------------------------
 ; G0
 ;-------------------------------------------
 IF :DEF:STM32G030xx :LOR: \
    :DEF:STM32G031xx :LOR: \
    :DEF:STM32G041xx :LOR: \
    :DEF:STM32G050xx :LOR: \
    :DEF:STM32G051xx :LOR: \
    :DEF:STM32G061xx :LOR: \
    :DEF:STM32G070xx :LOR: \
    :DEF:STM32G071xx :LOR: \
    :DEF:STM32G081xx :LOR: \
    :DEF:STM32G0B0xx :LOR: \
    :DEF:STM32G0B1xx :LOR: \
    :DEF:STM32G0C1xx

    INCLUDE g0\asm_g0.s
    INCLUDE rts_cm0.s
 ENDIF
 ;-------------------------------------------
 ; G4
 ;-------------------------------------------
 IF :DEF:STM32G431xx :LOR: \
    :DEF:STM32G441xx :LOR: \
    :DEF:STM32G471xx :LOR: \
    :DEF:STM32G473xx :LOR: \
    :DEF:STM32G474xx :LOR: \
    :DEF:STM32G484xx :LOR: \
    :DEF:STM32GBK1CB :LOR: \
    :DEF:STM32G491xx :LOR: \
    :DEF:STM32G4A1xx

    INCLUDE g4\asm_g4.s
    INCLUDE rts_cm3.s
 ENDIF
 ;-------------------------------------------
 ; F1
 ;-------------------------------------------
 IF :DEF:STM32F10X_LD :LOR: \
    :DEF:STM32F10X_MD :LOR: \
    :DEF:STM32F10X_HD :LOR: \
    :DEF:STM32F10X_XL :LOR: \
    :DEF:STM32F10X_CL :LOR: \
    :DEF:STM32F10X_LD_VL :LOR: \
    :DEF:STM32F10X_MD_VL :LOR: \
    :DEF:STM32F10X_HD_VL

    INCLUDE f1\asm_f1.s
    INCLUDE rts_cm3.s
 ENDIF
 ;-------------------------------------------
 END
