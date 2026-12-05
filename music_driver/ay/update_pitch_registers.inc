
; banjo sound driver
; Joe Kennedy 2024

; ix: channel
; iy: music_state
music_update_pitch_registers_ay:

    ; calculate note number
    call music_calc_fnum

    .ifdef BANJO_3_57MHZ

        ; at 3.57 mhz, the lowest note is A0 (note number 9)
        ld a, d
        cp a, 9
        jr nc, mupr_ay_pitch_ok

            ; force lower notes to note number 9
            ld de, 0x0900

        mupr_ay_pitch_ok:

    .endif

    push bc

    ; turn that into an fnum and octave
    ld hl, ay_tone_lookup
    call music_fnum_lookup

	; don't do anything when octave == 0
	ld a, b
	or a, a
	jr z, mupr_ay_no_shift

		; lower byte into a, so we can use rra
		ld a, l

		; divide the fnum by 2 for each octave
		mupr_ay_shift_octave_loop:

			srl h
			rra

			djnz mupr_ay_shift_octave_loop

		; restore lower byte into l
		ld l, a

    mupr_ay_no_shift:

    ; get port number in c
    ld c, (ix + channel.port)

    ; get fine pitch fnum register
    ; keep it in e
    ld a, (ix + channel.subchannel)
    add a, a
    ld e, a
    out (c), e

    ; write fine pitch
    inc c
    out (c), l
    dec c
    
    ; get coarse pitch register
    inc e
    out (c), e

    ; write coarse pitch
    inc c
    out (c), h

    pop bc

    jp music_update_pitch_registers_ay_done
