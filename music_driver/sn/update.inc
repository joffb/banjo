
; banjo sound driver
; Joe Kennedy 2023

; jumped to from music_update
; ix: channel
; iy: music state
banjo_update_channels_sn:

    call music_update_channel_sn
    call music_update_channel_sn
    call music_update_channel_sn
    call music_update_channel_sn

    ret

; ix: channel
; iy: music state
banjo_update_channel_sn:

    call music_update_channel_sn
    
    ret


; ix: channel
; iy: music state
music_update_channel_sn:

    ; process new line if necessary
    ; returns events in b and flags in c
    ld hl, music_command_jump_table_sn
    call music_process_new_line

    ; handle note-off
    bit CHAN_FLAG_BIT_NOTE_OFF, c
    jp nz, music_note_off_sn
    music_note_off_sn_done:

    ; store new value of flags
    ld (ix + channel.flags), c

    ; check that note on is set
    ; this should never be set if the channel is muted
    bit CHAN_FLAG_BIT_NOTE_ON, c
    jr z, mucsn_done

        ; are we in the noise channel 3?
        ld a, (ix + channel.subchannel)
        cp a, 0x3 << 5
        jr z, music_update_channel_sn_ch3

            ; subchannel in c
            ld c, a

            ; check if we need to update the pitch of this channel
            ld a, b
            and a, CHAN_EVENT_PITCH_CHANGED | CHAN_EVENT_VIBRATO | CHAN_EVENT_ARPEGGIO | CHAN_EVENT_SLIDE | CHAN_EVENT_ARP_MACRO 
            jp nz, music_update_pitch_registers_sn
            music_update_pitch_registers_sn_done:

            ; update volume if there's a volume macro or a volume change
            ; or there's been a master volume change event
            ld a, b
            and a, CHAN_EVENT_VOLUME_CHANGE | CHAN_EVENT_VOLUME_MACRO
            jp nz, music_volume_change_sn
            music_volume_change_sn_done:

            mucsn_done:

                ; clear temporary events
                ld a, b
                and a, CHAN_EVENT_VOLUME_MACRO | CHAN_EVENT_ARP_MACRO | CHAN_EVENT_VIBRATO | CHAN_EVENT_ARPEGGIO | CHAN_EVENT_SLIDE
                ld (ix + channel.events), a

                ; move on to next channel
                ld de, _sizeof_channel
                add ix,de

                ret

; ix: channel
; iy: music state
music_update_channel_sn_ch3:

    ; process ex macro
    bit CHAN_FLAG_BIT_EX_MACRO, c
    jr z, muc_sn_ch3_no_ex_macro
    
        call music_update_ex_macro

        ; get new noise mode
        ld a, (hl)
        
        ; check if the noise mode has changed
        cp a, (iy + music_state.noise_mode)
        jr z, muc_sn_ch3_no_ex_macro_noise_change

            ; get new noise mode value
            ; jump straight to pitch change to update the noise mode
            ld (iy + music_state.noise_mode), a
            jp music_update_pitch_registers_sn_ch3

    muc_sn_ch3_no_ex_macro_noise_change:
    muc_sn_ch3_no_ex_macro:

    ; check if we need to update the pitch of this channel
    ld a, b
    and a, CHAN_EVENT_PITCH_CHANGED | CHAN_EVENT_VIBRATO | CHAN_EVENT_ARPEGGIO | CHAN_EVENT_SLIDE | CHAN_EVENT_ARP_MACRO | CHAN_EVENT_WAVEDUTY_CHANGED 
    jr nz, music_update_pitch_registers_sn_ch3
    jp music_update_pitch_registers_sn_done


.ifdef BANJO_ALF

	banjo_sn_alf_wait:

        ; disable io
        ld a, (banjo_memory_control_value)
        set 2, a
        out (SMS_MEMORY_CONTROL_PORT), a

        ; read from alf ready register
        ; and loop until the lower nibble is 0xf
        bsaw_loop:

            in a, (0xf3)
            cpl
            and a, 0xf
            jr nz, bsaw_loop

        ; reenable io
        ld a, (banjo_memory_control_value)
        out (SMS_MEMORY_CONTROL_PORT), a

        ret

.endif