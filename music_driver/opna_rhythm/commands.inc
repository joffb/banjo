
; banjo sound driver
; Joe Kennedy 2025

mpnl_volume_change_opna_rhythm:

    ; prepare volume 
    ld a, (de)
    and a, 0x1f

    ; save in channel
    ld (ix + channel.volume), a

    ; don't do anything if muted
    bit CHAN_FLAG_BIT_MUTED, c
    jp nz, mpnl_command_done
        
        ; panning
        or a, 0x80 | 0x40
        ld l, a
        
        ; get register number
        ld a, (ix + channel.subchannel)
        add a, 0x18
        ld h, a
        
        call banjo_opn_write
        
        jp mpnl_command_done