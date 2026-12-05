
; banjo sound driver
; Joe Kennedy 2024

.ifndef BANJO_DISABLE_ARPEGGIO

    music_update_arpeggio:

        ; decrement arpeggio position and check if it has gone negative
        dec (ix + channel.effect1)
        jp m, mpct_arp_reset

            ; if it wasn't zero after decrementing, use the first value
            jr z, mpct_arp_val2

                ld a, (ix + channel.effect2)
                add a, h
		        ld h, a
                
                jp music_update_arpeggio_done

            ; if it was zero after decrementing, use the second value
            mpct_arp_val2:

                ld a, (ix + channel.effect3)
                add a, h
		        ld h, a

                jp music_update_arpeggio_done

        mpct_arp_reset:

            ; arp position has gone negative, reset it to 2
            ld (ix + channel.effect1), 2

            jp music_update_arpeggio_done

.endif
