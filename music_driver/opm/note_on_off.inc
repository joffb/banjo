
; banjo sound driver
; Joe Kennedy 2025

; bc : jump table address (preserve this!)
; ix : pointer to current channel
; iy : pointer to music state
music_note_off_opm:

	; clear note-off bit
	res CHAN_FLAG_BIT_NOTE_OFF, c
	
	; send note off
	ld h, 0x8
	ld a, (ix + channel.subchannel)
	and a, 0x7
	ld l, a
	call banjo_opm_write
	
	; send note-on if necessary
	bit CHAN_FLAG_BIT_NOTE_ON, c
	jp z, music_note_off_opm_done

		; send note on
		ld h, 0x8
		ld l, (ix + channel.subchannel)
		call banjo_opm_write

		jp music_note_off_opm_done
	