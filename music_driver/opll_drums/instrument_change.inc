
; banjo sound driver
; Joe Kennedy 2024


; bc : events and flags (preserve these!)
; iy: music_state
; ix: channel
music_instrument_change_opll_drums:

	; clear patch reload flag
    res CHAN_FLAG_BIT_PATCH_RELOAD, c
	
	; don't do anything if the channel is muted
	bit CHAN_FLAG_BIT_MUTED, c
	jp nz, music_instrument_change_opll_done

	; get instrument number
	ld a, (ix + channel.instrument_num)

	; don't do anything if the instrument is unset (== 0xff)
	cp a, 0xff
	jp z, music_instrument_change_opll_drums_done

		; get patch data pointer into hl
		call music_instrument_get_patch_data_ptr

		; is this a fixed-frequency patch?
		ld a, (hl)
		inc a
		jr z, music_fm_drum_change_fixed_freq

			; not fixed freq
			xor a, a
			ld (opll_drum_fixed_pitch_mode), a

			jp music_instrument_change_opll_drums_done

		music_fm_drum_change_fixed_freq:

			push bc

			; enable fixed pitch mode on drum trigger
			ld a, 1
			ld (opll_drum_fixed_pitch_mode), a

			; move to drum patch data
			inc hl

			; prepare b & c registers for use with outi
			ld b, 0
			ld c, OPLL_DATA_PORT

			; kick?
			ld a, 0x16
			out (OPLL_REG_PORT), a
			outi

			call banjo_opll_write_delay

			ld a, 0x26
			out (OPLL_REG_PORT), a
			outi

			call banjo_opll_write_delay

			; snare?
			ld a, 0x17
			out (OPLL_REG_PORT), a
			outi

			call banjo_opll_write_delay

			ld a, 0x27
			out (OPLL_REG_PORT), a
			outi
			
			call banjo_opll_write_delay
			
			; tom?
			ld a, 0x18
			out (OPLL_REG_PORT), a
			outi
			
			call banjo_opll_write_delay

			ld a, 0x28
			out (OPLL_REG_PORT), a
			outi

			pop bc

			jp music_instrument_change_opll_drums_done