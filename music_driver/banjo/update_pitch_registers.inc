
; banjo sound driver
; Joe Kennedy 2023


.ifndef BANJO_MINIMAL

; get fnum for note into de
; b: channel.events
; ix: channel
; iy: state
music_calc_fnum:

	; slide active?
	bit CHAN_EVENT_BIT_SLIDE, b
	jp nz, music_update_slide

	; get note into hl
	ld l, (ix + channel.freq)
	ld h, (ix + channel.freq + 1)

	.ifndef BANJO_DISABLE_ARPEGGIO

		; arp effect active?
		bit CHAN_EVENT_BIT_ARPEGGIO, b
		jp nz, music_update_arpeggio
		music_update_arpeggio_done:

	.endif

	.ifndef BANJO_DISABLE_ARP_MACRO

		; arp macro active?
		bit CHAN_EVENT_BIT_ARP_MACRO, b
		jp nz, music_update_arp_macro
		music_update_arp_macro_done:

	.endif

	.ifndef BANJO_DISABLE_VIBRATO

		; vibrato active?
		bit CHAN_EVENT_BIT_VIBRATO, b
		jp nz, music_update_vibrato
		music_update_vibrato_done:

	.endif

	music_update_slide_done:

	; return fnum in de
	ex de, hl

	ret

.endif

.ifdef BANJO_MINIMAL

; get fnum for note into de
; b: channel.events
; hl: tone lookup table address
; ix: channel
; iy: state
music_calc_fnum:

	; add the channel's midi note to the arpeggio note
	; then double to make it an offset into the fnum table
	ld a, (ix + channel.freq)
	add a, a

	; add to tone lookup table address in hl
	add a, l
	ld l, a
	adc a, h
	sub a, l
	ld h, a

	ld e, (hl)
	inc hl
	ld d, (hl)

	ret

.endif