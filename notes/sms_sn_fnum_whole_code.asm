
; find fnum between two fnums
; using shift and add like
; fnum_out = fnum[n] + (((fnum[n+1] - fnum[n]) * (fine_pitch >> 5)) / 8)

; de: note + fine pitch
mup_sn_square_new:

    push bc

    ld c, e

    ; offset into lookup table
    ld a, d
    add a, a
    add a, <sn_tone_lookup_whole
    ld l, a
    adc a, >sn_tone_lookup_whole
    sub a, l
    ld h, a

    ; get note fnum and the next fnum
    ld e, (hl)
    inc hl
    ld d, (hl)
    inc hl
    ld a, (hl)
    inc hl
    ld h, (hl)
    ld l, a

    push de

    ; find the difference between this note and the next
    sbc hl, de

    ld de, 0

    ; multiply by the top three bits of the fine pitch
    ; using shift and add 
    ex de, hl

    bit 5, c
    jr z, +
        add hl, de
    +:

    sla e
    rl d

    bit 6, c
    jr z, +
        add hl, de
    +:

    sla e
    rl d

    bit 7, c
    jr z, +
        add hl, de
    +:

    ; divide by 8
    sra h
    rr l

    sra h
    rr l

    sra h
    rr l

    ; add shift and added offset to the original fnum
    pop de
    add hl, de

    pop bc

    jp mup_sn_square_new_done

.include "fnums_sn_whole.inc"