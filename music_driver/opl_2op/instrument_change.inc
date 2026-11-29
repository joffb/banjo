
; banjo sound driver
; Joe Kennedy 2024

; bc : events and flags (preserve these!)
; iy: music_state
; ix: channel
music_instrument_change_opl_2op:

	; clear patch reload flag
    res CHAN_FLAG_BIT_PATCH_RELOAD, c

	; don't do anything if the channel is muted
	bit CHAN_FLAG_BIT_MUTED, c
	jp nz, music_instrument_change_opl_2op_done

	; get instrument number
	ld a, (ix + channel.instrument_num)

	; don't do anything if the instrument is unset (== 0xff)
	cp a, 0xff
	jp z, music_instrument_change_opl_2op_done
		
		; get patch data pointer into hl
		call music_instrument_get_patch_data_ptr

		; preserve bc
		push bc
		
		; get index of first operator for this channel, keep in c
		ld a, (ix + channel.subchannel)
		call banjo_opl_2op_get_first_slot_index
		ld c, a

		; write out values for operators
		ld b, 4
		mo2ic_loop:

			; set reg for first operator
			; move on by 0x20 for each set of slot operators
			ld a, c
			add a, 0x20
			out (OPL_REG_PORT), a

			; keep reg in c
			ld c, a

			; get reg value and write it out
			ld a, (hl)
			out (OPL_DATA_PORT), a
			inc hl

			call banjo_opl_write_delay

			; move on to second operator
			ld a, c
			add a, 3
			out (OPL_REG_PORT), a

			; get reg value and write it out
			ld a, (hl)
			out (OPL_DATA_PORT), a
			inc hl

			call banjo_opl_write_delay

			djnz mo2ic_loop

		; feedback and algorithm/connection register

		; set reg for channel
		ld a, 0xc0
		add a, (ix + channel.subchannel)
		out (OPL_REG_PORT), a

		; get reg value and write it out
		ld a, (hl)
		out (OPL_DATA_PORT), a
		inc hl
		
		call banjo_opl_write_delay

		; waveform registers

		; set reg for first operator
		ld a, c
		or a, 0xe0
		out (OPL_REG_PORT), a

		; keep reg in c
		ld c, a

		; get reg value and write it out
		ld a, (hl)
		out (OPL_DATA_PORT), a
		inc hl

		call banjo_opl_write_delay

		; move on to second operator
		ld a, c
		add a, 3
		out (OPL_REG_PORT), a

		; get reg value and write it out
		ld a, (hl)
		out (OPL_DATA_PORT), a
		inc hl

		; store pointer to rest of patch data
		; used for volume changes
		ld (ix + channel.gp2), l
		ld (ix + channel.gp3), h

		; restore bc
		pop bc

		jp music_instrument_change_opl_2op_done


