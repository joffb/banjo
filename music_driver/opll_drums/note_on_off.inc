
; banjo sound driver
; Joe Kennedy 2023

; bc : jump table address (preserve this!)
; de : instruction pointer (preserve this!)
; ix : pointer to current channel
; iy : pointer to music state
music_note_off_opll_drums:

	; clear note-off bit
	res CHAN_FLAG_BIT_NOTE_OFF, c

	; set note-off bit in opll_drum_note_offs
	ld hl, opll_drum_note_offs
	ld a, (ix + channel.gp2)
	or a, (hl)
	ld (hl), a

	; stop here if the note isn't on
	bit CHAN_FLAG_BIT_NOTE_ON, c
	jp z, music_note_off_opll_drums_done

		; set note-on bit in opll_drum_note_ons
		ld hl, opll_drum_note_ons
		ld a, (ix + channel.gp2)
		or a, (hl)
		ld (hl), a

		jp music_note_off_opll_drums_done
