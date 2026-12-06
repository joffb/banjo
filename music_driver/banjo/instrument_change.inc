
; banjo sound driver
; Joe Kennedy 2023

; ix: channel
; iy: state
; a: new instrument number
mpnl_instrument_change:

	; don't do anything if the instrument number is the same
	ld a, (de)
	cp a, (ix + channel.instrument_num)
	jp z, mpnl_skip_2_byte_command

	; preserve de
	push hl
	push de

	; store the new instrument number in the channel
	ld (ix + channel.instrument_num), a
	
    .assert _sizeof_instrument == 10   ; ensure that an instrument is the size we think it is!

	; get instrument pointer by doing instrument_num * 10
	ld l, a
	ld h, 0
	
	; * 2
	add hl, hl

	; keep * 2 for later
	ld d, h
	ld e, l
	
	; * 8
	add hl, hl
	add hl, hl
	
	; * 10
	add hl, de
	
	; offset into instrument data
	ld e, (iy + music_state.instrument_ptrs)
	ld d, (iy + music_state.instrument_ptrs + 1)
	add hl, de

	; set macro flags in flags byte
	; as well as patch reload flag
	ld a, c
	and a, ~(CHAN_FLAG_EX_MACRO)
	or a, (hl)
	or a, CHAN_FLAG_PATCH_RELOAD
	ld c, a
	
	inc hl 

	; set macro flags in events byte
	ld a, b
	and a, ~(CHAN_EVENT_VOLUME_MACRO | CHAN_EVENT_ARP_MACRO)
	or a, (hl)
	ld b, a

	; move to volume macro info in instrument
	inc hl

	; get channel struct ptr ix into de
	; pointing at volume_macro_ptr
	ld a, channel.volume_macro_ptr
	add a, ixl
	ld e, a
	adc a, ixh
	sub a, e
	ld d, a

	; preserve bc
	push bc

	; copy over volume macro ptr
	ldi
	ldi
	; copy over arp macro ptr
	ldi
	ldi
	; copy over ex macro ptr
	ldi
	ldi

	; restore bc and de
	pop bc
	pop de
	pop hl
	
	inc de
	jp mpnl_loop
	

; used to e.g. restore FM patches after unmuting
; ix: channel
; iy: state
music_instrument_get_patch_data_ptr:

	; preserve de
	push de

	; get instrument number in hl
	ld l, a
	ld h, 0

	.assert _sizeof_instrument == 10   ; ensure that an instrument is the size we think it is!

	; * 2
	add hl, hl
	
	; keep * 2 for later
	ld d, h
	ld e, l

	; * 8
	add hl, hl
	add hl, hl
	
	; * 10
	add hl, de

	; offset into instrument
	ld e, (iy + music_state.instrument_ptrs)
	ld d, (iy + music_state.instrument_ptrs + 1)
	add hl, de

	; offset to instrument patch data pointer
	ld de, instrument.instrument_patch_data
	add hl, de

	; get instrument patch data pointer in hl
	ld a, (hl)
	inc hl
	ld h, (hl)
	ld l, a

	pop de

	ret