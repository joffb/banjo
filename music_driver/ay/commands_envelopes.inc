
; banjo sound driver
; Joe Kennedy 2024

; commands will be jumped to from music_process_new_line

; switch envelopes on by updating envelope bit in channel volume
; bc : events and flags (preserve these!)
; de : instruction pointer (preserve this!)
mpnl_ay_env_on:

    ; flag volume change
    set CHAN_EVENT_BIT_VOLUME_CHANGE, b

    ; update envelope bit
    set 4, (ix + channel.gp1)

    jp mpnl_loop


; switch envelopes off by updating envelope bit in channel volume
; bc : events and flags (preserve these!)
; de : instruction pointer (preserve this!)
mpnl_ay_env_off:

    ; flag volume change
    set CHAN_EVENT_BIT_VOLUME_CHANGE, b

    ; update envelope bit
    res 4, (ix + channel.gp1)

    jp mpnl_loop


; change shape of envelope
; bc : events and flags (preserve these!)
; de : instruction pointer (preserve this!)
mpnl_ay_env_shape:

    ; check if the channel is muted
    bit CHAN_FLAG_BIT_MUTED, c
    jp nz, mpnl_skip_2_byte_command

    ; preserve flags
    push bc

    ; get i/o port
    ld c, (ix + channel.port)

    ; reg envelope shape register
    ld a, 13
    out (c), a

    ; get new shape and write it
    ld a, (de)
    inc c
    out (c), a

    ; restore flags
    pop bc

    ; move to next command
    inc de
    jp mpnl_loop


; set high bit of envelope period
; bc : events and flags (preserve these!)
; de : instruction pointer (preserve this!)
mpnl_ay_env_period_hi:

	; check if the channel is muted
	bit CHAN_FLAG_BIT_MUTED, c
	jp nz, mpnl_skip_2_byte_command

        ; preserve flags
        push bc

        ; get i/o port
        ld c, (ix + channel.port)

        ; reg envelope period high byte
        ld a, 12
        out (c), a

        ; get new high byte and write it
        ld a, (de)
        inc c
        out (c), a

        ; restore flags
        pop bc

        ; move to next command
        inc de
        jp mpnl_loop


; set low bit of envelope period
; bc : events and flags (preserve these!)
; de : instruction pointer (preserve this!)
mpnl_ay_env_period_lo:

	; check if the channel is muted
	bit CHAN_FLAG_BIT_MUTED, c
	jp nz, mpnl_skip_2_byte_command

        ; preserve flags
        push bc

        ; get i/o port
        ld c, (ix + channel.port)

        ; reg envelope period low byte
        ld a, 11
        out (c), a

        ; get new low byte and write it
        ld a, (de)
        inc c
        out (c), a

        ; restore flags
        pop bc

        ; move to next command
        inc de
        jp mpnl_loop


; set both high and low bytes of envelope period
; bc : events and flags (preserve these!)
; de : instruction pointer (preserve this!)
mpnl_ay_env_period_word:

	; check if the channel is muted
	bit CHAN_FLAG_BIT_MUTED, c
	jp nz, mpnl_skip_3_byte_command

        ; preserve flags
        push bc

        ; get i/o port
        ld c, (ix + channel.port)

        ; reg envelope period low byte
        ld a, 11
        out (c), a

        ; get new low byte and write it
        ld a, (de)
        inc c
        out (AY_DATA_WRITE), a
        dec c

        ; reg envelope period high byte
        ld a, 12
        out (c), a

        ; get new high byte and write it
        inc de
        ld a, (de)
        inc c
        out (c), a

        ; restore flags
        pop bc

        ; move to next command
        inc de
        jp mpnl_loop



