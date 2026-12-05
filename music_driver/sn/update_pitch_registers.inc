
; banjo sound driver
; Joe Kennedy 2024

; b: events
; iy: music_state
; ix: channel we're updating
music_update_pitch_registers_sn_ch3:

    ; we're in a noise channel
    ; get noise mode
    ld a, (iy + music_state.noise_mode)

    ; fixed pitch mode or ch3 pitch mode?
    bit 1, a
    jp z, music_update_noise_mode_sn_fixed_pitch

        ; for pitched noise it uses channel 3's pitch
        ; we want to write to the last square channel's pitch instead
        ld c, 0x2 << 5

        ; white noise or periodic noise?
        bit 0, a
        jr nz, munmsn_ch3_white

            ; ch3 pitch, periodic noise
            ld a, 0x80 | (0x3 << 5) | 0x3
            out (SN76489_PORT), a

            jp music_update_pitch_registers_sn

        munmsn_ch3_white:
        
            ; ch3 pitch, white noise
            ld a, 0x80 | (0x3 << 5) | 0x7
            out (SN76489_PORT), a
        
            jp music_update_pitch_registers_sn
    

; a: noise mode
; b: events
; iy: music_state
; ix: channel we're updating
music_update_noise_mode_sn_fixed_pitch:

    ; calculate note number
    call music_calc_fnum

    ; get note number mod 12
    ld a, d
    add a, <music_divmod12
    ld e, a
    adc a, >music_divmod12
    sub a, e
    ld d, a
    ld a, (de)
    rrca
    rrca
    rrca
    rrca
    and a, 0xf

    ; anything > 2 should be set to 2
    cp a, 3
    jr c, munmsn_fixed_lt_three

        ld a, 2

    munmsn_fixed_lt_three:

    ; actual value should be 2 minus this value
    neg
    add a, 2

    ; white noise or periodic noise?
    bit 0, (iy + music_state.noise_mode)
    jr nz, munmsn_fixed_white

        ; fixed pitch, periodic noise
        or a, 0x80 | (0x3 << 5)
        out (SN76489_PORT), a

        jp music_update_pitch_registers_sn_done

    munmsn_fixed_white:
    
        ; fixed pitch, white noise
        or a, 0x80 | (0x3 << 5) | 0x4
        out (SN76489_PORT), a

        jp music_update_pitch_registers_sn_done


; b: events
; c: channel number
; iy: music_state
; ix: channel we're updating
music_update_pitch_registers_sn:

    ; calculate note number
    call music_calc_fnum

    .ifdef BANJO_3_57MHZ

        ; at 3.57 mhz, the lowest note is A0 (note number 9)
        ld a, d
        cp a, 9
        jr nc, muprsn_pitch_ok

            ; force lower notes to note number 9
            ld de, 0x0900

        muprsn_pitch_ok:

    .endif

    push bc

    ; turn that into an fnum and octave
    ld hl, sn_tone_lookup
    call music_fnum_lookup

    ; shift fnum to the correct octave
    ; the fnum as loaded from the table is effectively pre-shifted
    ; to be octave 4 with the upper 6 bits of the 10-bit period
    ; in the upper byte, so the shifts are +/- from octave 4
    ld a, b
    sub a, 4
    jr z, muprsn_no_shift
    jr c, muprsn_shift_negative
    
        ld b, a
        
        muprsn_shift_pos_loop:
            srl h
            rr l
            djnz muprsn_shift_pos_loop

        jr muprsn_shift_done

    muprsn_shift_negative:
        
        neg
        ld b, a

        muprsn_shift_neg_loop:
            add hl, hl
            djnz muprsn_shift_neg_loop

    muprsn_no_shift:
    muprsn_shift_done:

    ; do some rounding
    ld de, 0x0008
    add hl, de

    pop bc

    ; prepare note value for writing to chip
    ; isolate lower nibble
    ; rotate upper bits down and mask
    ld a, l
    rlca
    rlca
    rlca
    rlca
    and a, 0x0f
    
    ; set latch bit
    ; and combine with channel number
    or a, 0x80
    or a, c

    ; output first byte of tone data        
    .ifdef BANJO_SMS

        out (SN76489_PORT), a

    .else

        ld c, (ix + channel.port)
        out (c), a

    .endif
    
    ; ALF TEST
    ; additional write delay
    .ifdef BANJO_ALF
        call banjo_sn_alf_wait
    .endif

    ; get upper four bits of lower byte of fnum
    ; or with lower two bits of upper byte of fnum
    ld a, h
    and a, 0x3f

    ; output second byte of tone data
    .ifdef BANJO_SMS

        out (SN76489_PORT), a

    .else

        out (c), a

    .endif

    ; ALF TEST
    ; additional write delay
    .ifdef BANJO_ALF
        call banjo_sn_alf_wait
    .endif

    ; done
    jp music_update_pitch_registers_sn_done
    
