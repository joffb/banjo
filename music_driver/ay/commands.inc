
; banjo sound driver
; Joe Kennedy 2024

; commands will be jumped to from music_process_new_line

music_ay_channel_mix_masks:
    .db 0xf6
    .db 0xed
    .db 0xdb


; bc : events and flags (preserve these!)
; de : instruction pointer (preserve this!)
mpnl_ay_channel_mix:

    ; check if the channel is muted
    bit CHAN_FLAG_BIT_MUTED, c
    jp nz, mpnl_skip_2_byte_command

        ; preserve flags/events
        push bc

        ; get i/o port
        ld c, (ix + channel.port)

        ld a, (ix + channel.subchannel)
        ld hl, music_ay_channel_mix_masks

        ; get address of mix mask into de
        add a, l
        ld l, a
        adc a, h
        sub a, l
        ld h, a

        ; get current mix
        ld a, 7
        out (c), a
        inc c

        .ifdef BANJO_MSX
        inc c
        .endif

        in a, (c)

        ; mask out values
        and a, (hl)

        ; combine with new values
        ex de, hl
        or a, (hl)
        ex de, hl

        ; output
        
        .ifdef BANJO_MSX
        dec c
        .endif

        out (c), a

        ; restore flags/events
        pop bc

        ; move to next command
        inc de
        jp mpnl_loop


; bc : events and flags (preserve these!)
; de : instruction pointer (preserve this!)
mpnl_ay_noise_pitch:

    ; check if the channel is muted
    bit CHAN_FLAG_BIT_MUTED, c
    jp nz, mpnl_skip_2_byte_command

		; preserve c
		push bc

        ; get i/o port
        ld c, (ix + channel.port)

        ; select noise reg
        ld a, 6
        out (c), a

        ; get noise amount and write it
        ld a, (de)
        inc c
        out (c), a

		; restore c
		pop bc

        ; move to next command
        inc de
        jp mpnl_loop
