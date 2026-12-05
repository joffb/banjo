
; banjo sound driver
; Joe Kennedy 2024

; bc : events and flags (preserve these!)
; ix : pointer to current channel
; iy : pointer to music state
music_note_off_ay:

	; clear note-off bit
	res CHAN_FLAG_BIT_NOTE_OFF, c

	; stop here if the note is on
	bit CHAN_FLAG_BIT_NOTE_ON, c
	jp nz, music_note_off_ay_done

		; otherwise silence the channel

		; preserve c
		ld l, c

        ; get i/o port
        ld c, (ix + channel.port)

		; update volume level on chip
		; select volume register
		ld a, (ix + channel.subchannel)
		add a, 8
		out (c), a

		; write 0 to register
		; setting note volume to 0 and switching off envelope
		xor a, a
		inc c
		out (c), a

		; restore c
		ld c, l

		jp music_note_off_ay_done
