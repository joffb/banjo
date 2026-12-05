
; banjo sound driver
; Joe Kennedy 2023

; bc : events and flags (preserve these!)
; de : instruction pointer (preserve this!)
; ix : pointer to current channel
; iy : pointer to music state
music_note_off_opn:

	; clear note-off bit
	res CHAN_FLAG_BIT_NOTE_OFF, c

	; send note-off
	ld h, 0x28
	ld a, (ix + channel.subchannel)
	and a, 0xf
	ld l, a
	call banjo_opn_write

	; send note-on if necessary
	bit CHAN_FLAG_BIT_NOTE_ON, c
	jp z, music_note_off_opn_done
	
		; send note-on
		ld h, 0x28
		ld l, (ix + channel.subchannel)
		call banjo_opn_write

		jp music_note_off_opn_done
		