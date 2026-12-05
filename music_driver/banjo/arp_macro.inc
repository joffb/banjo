
; banjo sound driver
; Joe Kennedy 2026

.ifndef BANJO_DISABLE_ARP_MACRO

    music_update_arp_macro:

        ; preserve current pitch
        push hl
        push bc

        ; get macro position and pointer
        ; then run macro update
        ld c, (ix + channel.arp_macro_pos)
        ld e, (ix + channel.arp_macro_ptr)
        ld d, (ix + channel.arp_macro_ptr + 1)

        call music_macro_update

        ; save new macro position
        ld (ix + channel.arp_macro_pos), c

        ; get arp macro val
        ld a, (hl)

        ; restore current pitch
        pop bc
        pop hl

        ; check if arp macro val is absolute
        bit 7, a
        jr nz, mnc_arp_macro_absolute

            ; relative arp macro
            ; sign extend bit 6 into bit 7
            rla
            sra a

            ; add arp macro val to the note part of the fnum
            add a, h
            ld h, a

            jp music_update_arp_macro_done

        mnc_arp_macro_absolute:
            
            ; absolute arp macro
            ; set note part of the fnum to the add arp macro val
            and a, 0x7f
            ld h, a

            jp music_update_arp_macro_done

.endif
