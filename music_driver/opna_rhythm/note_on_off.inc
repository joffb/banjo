
; banjo sound driver
; Joe Kennedy 2026

music_note_off_opna_rhythm:

	; clear note-off bit
	res CHAN_FLAG_BIT_NOTE_OFF, c

    ; set note-off flag for this channel
    ld hl, banjo_opna_rhythm_note_offs
    ld a, (hl)
    or a, (ix + channel.gp1)
    ld (hl), a 

	; send note-on if necessary
	bit CHAN_FLAG_BIT_NOTE_ON, c
	jp z, music_note_off_opna_rhythm_done

        ; set note-on flag for this channel
        ld hl, banjo_opna_rhythm_note_ons
        ld a, (hl)
        or a, (ix + channel.gp1)
        ld (hl), a 

        jp music_note_off_opna_rhythm_done