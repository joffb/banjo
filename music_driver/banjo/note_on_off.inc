
; banjo sound driver
; Joe Kennedy 2024

; handle note-on stuff common between all channel types
; a: midi number
; bc : events and flags (preserve these!)
; de : instruction pointer (preserve this!)
; hl : command jump table pointer (preserve this!)
; ix: channel
; iy: music_state
mpnl_note_on:

	; move instruction pointer on
	inc de

	; remove uppermost bit of note number
	and a, 0x7f

	; channel muted?
	bit CHAN_FLAG_BIT_MUTED, c
	jr nz, mno_muted

		; set note-on bit
		set CHAN_FLAG_BIT_NOTE_ON, c

		; clear macro release bit
		res CHAN_FLAG_BIT_MACRO_RELEASE, c

		; mark pitch and volume as requiring update
		set CHAN_EVENT_BIT_PITCH_CHANGED, b
		set CHAN_EVENT_BIT_VOLUME_CHANGE, b
		
		; decide where to put fnum depending on portamento mode
		bit CHAN_EVENT_BIT_SLIDE, b
		jr z, mnon_no_portamento

			; is portamento on?
			bit 2, (ix + channel.effect3)
			jr z, mnon_no_portamento

				; portamento on, put fnum in target_freq
				ld (ix + channel.target_freq), a

				; check high byte of freq
				; if it's >= 0x80 that implies no notes have played so far
				; so we write to freq too, by falling through below
				bit 7, (ix + channel.freq + 1)
				jp z, mpnl_loop

					; put fnum in freq
					ld (ix + channel.freq), 0
					ld (ix + channel.freq + 1), a

					jp mpnl_loop

		mnon_no_portamento:

			; portamento off
			
			; put fnum in freq
			ld (ix + channel.freq), 0
			ld (ix + channel.freq + 1), a

			; if legato is on, we don't need to reset the macro or send note-off
			; could be set by legato effect or portamento
			bit CHAN_FLAG_BIT_LEGATO, c
			jp nz, mpnl_loop

				; set note-off bit
				set CHAN_FLAG_BIT_NOTE_OFF, c

				xor a, a

				; reset vibrato/arp effect position
				ld (ix + channel.effect1), a
				
				; reset macro positions
				ld (ix + channel.volume_macro_pos), a

				.ifndef BANJO_DISABLE_ARP_MACRO
				ld (ix + channel.arp_macro_pos), a
				.endif

				ld (ix + channel.ex_macro_pos), a

				jp mpnl_loop

	mno_muted:

		; clear note-on bit
		res CHAN_FLAG_BIT_NOTE_ON, c

		; put fnum in freq
		ld (ix + channel.freq), 0
		ld (ix + channel.freq + 1), a

		; don't bother doing anything else
		jp mpnl_loop


; bc : events and flags (preserve these!)
; de : instruction pointer (preserve this!)
mpnl_note_off:

	; clear note-on flag
	res CHAN_FLAG_BIT_NOTE_ON, c

	; only trigger a note-off if we aren't muted
	bit CHAN_FLAG_BIT_MUTED, c
	jp nz, mpnl_command_done_one_byte_command

		; set note-off flag
		set CHAN_FLAG_BIT_NOTE_OFF, c

		jp mpnl_command_done_one_byte_command
