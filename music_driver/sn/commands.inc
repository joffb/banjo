
; banjo sound driver
; Joe Kennedy 2024

; commands will be jumped to from music_process_new_line

; bc : events and flags (preserve these!)
; de : instruction pointer (preserve this!)
mpnl_sn_noise_mode:

	; get new noise mode
	ld a, (de)

	; move to next command
	inc de

	; don't update variable or flag a duty change if the noise mode is the same
	; to avoid resetting the lfsr
	cp a, (ix + channel.gp1)
	jp z, mpnl_loop
		
		; store for later w/ flag to say that the mode has changed
		ld (ix + channel.gp1), a

		; flag that the noise mode has been changed
		set CHAN_EVENT_BIT_WAVEDUTY_CHANGED, b
		
		jp mpnl_loop

	
; bc : events and flags (preserve these!)
; de : instruction pointer (preserve this!)
mpnl_game_gear_pan:

	; preserve jump table address
	push hl

	; get pan value in l
	ld a, (de)
	ld l, a

	; get pan mask
	inc de
	ld a, (de)

	; mask off current music state pan value
	and a, (iy + music_state.panning)

	; update with new pan value
	or a, l
	ld (iy + music_state.panning), a
	ld l, a

	; check if we're in game gear mode
	ld a, (banjo_system_flags)
	bit SYS_FLAG_BIT_GG, a
	jr z, mpnl_game_gear_pan_muted

		; update chip if this channel isn't muted
		bit CHAN_FLAG_BIT_MUTED, c
		jr nz, mpnl_game_gear_pan_muted
		
			ld a, l
			out (GAME_GEAR_PAN_PORT), a

	mpnl_game_gear_pan_muted:

	; restore jump table address
	pop hl

	; move to next command
	inc de

	jp mpnl_loop
