
; banjo sound driver
; Joe Kennedy 2023

; stop the currently playing song and silence all channels
banjo_song_stop:

    ; do nothing if a song isn't playing
    ld a, (song_playing)
    or a, a
    ret z

        push ix
        push iy

        ld ix, song_channels
        ld iy, song_state

        ld hl, song_channels
        ld de, _sizeof_channel
        ld b, (iy + music_state.channel_count)

        banjo_song_stop_loop:

            ; if there's a note-on and it's not muted
            ; we want to trigger a note-off
            ld a, (hl)
            and a, CHAN_FLAG_MUTED | CHAN_FLAG_NOTE_ON
            cp a, CHAN_FLAG_NOTE_ON
            jr nz, bssl_already_muted

                ; clear note-on bit
                ; set note-off bit
                res CHAN_FLAG_BIT_NOTE_ON, (hl)
                set CHAN_FLAG_BIT_NOTE_OFF, (hl)

            bssl_already_muted:

            ; move to next channel
            add hl, de
            djnz banjo_song_stop_loop

        ; clear process new line flag
        res STATE_FLAG_BIT_PROCESS_NEW_LINE, (iy + music_state.flags)

		; get pointer to channel update call & jump to it
        ; this will process any note-offs
		ld l, (iy + music_state.channel_update_call)
		ld h, (iy + music_state.channel_update_call + 1)
		call banjo_jp_hl

        pop iy
        pop ix

        ; mark song as not playing
        xor a, a
        ld (song_playing), a

        ret