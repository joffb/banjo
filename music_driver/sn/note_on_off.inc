
; banjo sound driver
; Joe Kennedy 2023


; bc : events and flags (preserve these!)
; ix : channel
; iy : music state
music_note_off_sn:

	; clear note-off bit
	res CHAN_FLAG_BIT_NOTE_OFF, c

	; stop here if the note is on
	bit CHAN_FLAG_BIT_NOTE_ON, c
	jp nz, music_note_off_sn_done

		; otherwise silence the channel

		; get channel (already shifted to the correct position)
		ld a, (ix + channel.subchannel)

		; set latch = 1, type = volume, volume = 0
		or a, 0x9f

		; write to chip
		.ifdef BANJO_SMS

			out (SN76489_PORT), a

		.else

			; preserve c
			ld l, c

			ld c, (ix + channel.port)
			out (c), a

			; restore c
			ld l, c
			
		.endif

		; ALF TEST
		; additional write delay
		.ifdef BANJO_ALF
			call banjo_sn_alf_wait
		.endif

		
		jp music_note_off_sn_done
