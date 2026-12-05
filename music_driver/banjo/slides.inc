

; banjo sound driver
; Joe Kennedy 2025

music_update_slide:

	; slide amount in hl
	ld h, 0
	ld l, (ix + channel.effect2)

	; slide multiplier
	add hl, hl
	add hl, hl
	add hl, hl

	; slide amount in de
	ex de, hl

	; get current freq
	ld l, (ix + channel.freq)
	ld h, (ix + channel.freq + 1)

	; check slide type 
	ld a, (ix + channel.effect3)
	dec a
	jr nz, mus_not_up

		; slide up
		add hl, de

		; check if the slide has gone too high
		bit 7, h
		jr z, mus_slide_done

			; cap value
			ld hl, 0x7f00
			jr mus_slide_done

	mus_not_up:
	dec a
	jr nz, mus_not_down

		; slide down
		sbc hl, de

		; check if the slide has gone too low
		jr nc, mus_slide_done

			; cap value
			ld hl, 0x0000
			jr mus_slide_done

	mus_not_down:

		; portamento
		; which direction? 
		ld a, (ix + channel.target_freq)
		cp a, h
		jr c, mus_porta_down

			; portamento up
			add hl, de

			; have we passed the target note?
			cp a, h
			jr nc, mus_slide_done
			jr mus_porta_target_passed 

		mus_porta_down:

			; portamento down
			sbc hl, de
			
			; have we passed the target note?
			cp a, h
			jr c, mus_slide_done
			jr mus_porta_target_passed

		mus_porta_target_passed:

			; portamento done
			; set to whole note and clear slide bit
			ld h, a
			ld l, 0
			res CHAN_EVENT_BIT_SLIDE, b

	mus_slide_done:

		ld (ix + channel.freq), l
		ld (ix + channel.freq + 1), h

		jp music_update_slide_done