
; banjo sound driver
; Joe Kennedy 2026

music_volume_change_opna_rhythm:
    
    ; don't do anything if muted
    bit CHAN_FLAG_BIT_MUTED, c
    jp nz, music_volume_change_opna_rhythm_done
        
        ; get volume
        ld a, (ix + channel.volume)

        ; panning
        or a, 0x80 | 0x40
        ld l, a
        
        ; get register number
        ld a, (ix + channel.subchannel)
        add a, 0x18
        ld h, a
        
        call banjo_opn_write
        
        jp music_volume_change_opna_rhythm_done