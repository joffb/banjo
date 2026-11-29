
; banjo sound driver
; Joe Kennedy 2024

; bc : events and flags (preserve these!)
; iy: music_state
; ix: channel
music_instrument_change_opll:

	; clear patch reload flag
    res CHAN_FLAG_BIT_PATCH_RELOAD, c

	; don't do anything if the channel is muted
	bit CHAN_FLAG_BIT_MUTED, c
	jp nz, music_instrument_change_opll_done

	; get instrument number
	ld a, (ix + channel.instrument_num)

	; don't do anything if the instrument is unset (== 0xff)
	cp a, 0xff
	jp z, music_instrument_change_opll_done

		; get patch data pointer into hl
		call music_instrument_get_patch_data_ptr

		; store the patch number shifted left by 4
		ld a, (hl)
		ld (ix + channel.gp1), a
		inc hl

		; don't write fm patch data unless this is the user patch 0
		or a, a
		jp nz, music_instrument_change_opll_done

			; preserve bc
			push bc
			
			; 8 registers, multiplied by 2
			; as b will be decremented by both outi and djnz
			ld b, 16

			; destination for outi
			ld c, OPLL_DATA_PORT
			
			; start at register 0
			xor a, a
			
			music_instrument_change_opll_patch:
			
				; set opll register
				out (OPLL_REG_PORT), a
				inc a
				
				; write new value from (hl)
				outi
				
				call banjo_opll_write_delay
				
				; reached the last register?
				djnz music_instrument_change_opll_patch
				
			; restore bc
			pop bc

			jp music_instrument_change_opll_done


