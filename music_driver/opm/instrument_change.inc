
; banjo sound driver
; Joe Kennedy 2025

; bc : events and flags (preserve these!)
; iy: music_state
; ix: channel
music_instrument_change_opm:

	; clear patch reload flag
    res CHAN_FLAG_BIT_PATCH_RELOAD, c

	; don't do anything if the channel is muted
	bit CHAN_FLAG_BIT_MUTED, c
	jp nz, music_instrument_change_opm_done

	; get instrument number
	ld a, (ix + channel.instrument_num)

	; don't do anything if the instrument is unset (== 0xff)
	cp a, 0xff
	jp z, music_instrument_change_opm_done

        ; preserve bc and de
        push bc
        push de

		; get patch data pointer into hl
		call music_instrument_get_patch_data_ptr

        ; patch pointer into de
        ex de, hl

        ; 0x20 - fb/connect
        ; select register for this channel
        ld a, (ix + channel.subchannel)
        and a, 0x7
        add a, 0x20

        ld h, a
        ld a, (de)
        ld l, a
        call banjo_opm_write

        ; move patch pointer on
        inc de

        ; 0x38 - pms/ams
        ; move register to correct number
        ld a, h
        add a, 0x18
        ld h, a

        ld a, (de)
        ld l, a
        call banjo_opm_write

        ; move patch pointer on
        inc de

        ; operators loop
        ld b, 6 * 4

        mpnm_opm_ic_ops_loop:

            ; move register to next operator slot
            ld a, h
            add a, 0x8
            ld h, a

            ld a, (de)
            ld l, a
            call banjo_opm_write

            ; move patch pointer on
            inc de

            djnz mpnm_opm_ic_ops_loop

        ; patch pointer in hl
        ex de, hl

        ; operator enable value for key-on
        ; combine with subchannel
        ld a, (ix + channel.subchannel)
        and a, 0x7
        or a, (hl)
        ld (ix + channel.subchannel), a

        inc hl

        ; store panning/alg/fb register
        ld a, (hl)
        ld (ix + channel.gp1), a

        inc hl

        ; store pointer to rest of patch data
		; used for volume changes
		ld (ix + channel.gp2), l
		ld (ix + channel.gp3), h

        ; restore bc and de
        pop de
        pop bc

	    jp music_instrument_change_opm_done
