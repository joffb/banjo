
; banjo sound driver
; Joe Kennedy 2024

music_volume_change_opll:

    ; choose volume register
    ld a, (ix + channel.subchannel)
    add a, 0x30
    out (OPLL_REG_PORT), a
    
    ; calculate volume w/ volume macros and master volume
    ld a, (iy + music_state.master_volume)
    call music_calculate_volume_0x0f
    
    ; convert to opll volume
    neg
    add a, c

    ; get current patch which is the upper nibble of the volume reg
    ; and combine with new volume level
    or a, (ix + channel.gp1)

    ; write new value
    out (OPLL_DATA_PORT), a

    jp music_volume_change_opll_done