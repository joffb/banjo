
; banjo sound driver
; Joe Kennedy 2024

.ifndef BANJO_DISABLE_VIBRATO

; out = ""; for (i = 0; i < 16; i++) { row = []; for (j = 0; j < 16; j++) { row.push(Math.floor(Math.sin((Math.PI/32) * j) * (i + 1) * 16));} out += ("\t.db " + row.join(",") + "\n"); } console.log(out);

; quarter of sine table
; 16 rows, one for each vibrato amplitude
; 16 values per row, other quadrants of sine are calculated
music_vibrato_table:
    .db 0,1,3,4,6,7,8,10,11,12,13,14,14,15,15,15
	.db 0,3,6,9,12,15,17,20,22,24,26,28,29,30,31,31
	.db 0,4,9,13,18,22,26,30,33,37,39,42,44,45,47,47
	.db 0,6,12,18,24,30,35,40,45,49,53,56,59,61,62,63
	.db 0,7,15,23,30,37,44,50,56,61,66,70,73,76,78,79
	.db 0,9,18,27,36,45,53,60,67,74,79,84,88,91,94,95
	.db 0,10,21,32,42,52,62,71,79,86,93,98,103,107,109,111
	.db 0,12,24,37,48,60,71,81,90,98,106,112,118,122,125,127
	.db 0,14,28,41,55,67,80,91,101,111,119,126,133,137,141,143
	.db 0,15,31,46,61,75,88,101,113,123,133,141,147,153,156,159
	.db 0,17,34,51,67,82,97,111,124,136,146,155,162,168,172,175
	.db 0,18,37,55,73,90,106,121,135,148,159,169,177,183,188,191
	.db 0,20,40,60,79,98,115,131,147,160,172,183,192,199,204,206
	.db 0,21,43,65,85,105,124,142,158,173,186,197,206,214,219,222
	.db 0,23,46,69,91,113,133,152,169,185,199,211,221,229,235,238
	.db 0,25,49,74,97,120,142,162,181,197,212,225,236,244,251,254

; ix: current channel
; iy: music state
music_update_vibrato:

    ; add to counter, wraps around at 64
    ld a, (ix + channel.effect1)
    add a, (ix + channel.effect2)

    ; store new value
    ld (ix + channel.effect1), a

    ; reverse index into table when counter is between 16-31 and 48-63
    ; if bit 4 is set (16)
    bit 4, a
    jr z, mvu_no_reverse

        cpl

    mvu_no_reverse:

    ; lower 4 bits value will be used as index 
    ; to look up within a row of music_vibrato_table
    ; index into the table
    ; vibrato_depth used to select a row within music_vibrato_table
    and a, 0xf
    or a, (ix + channel.effect3)
    add a, <music_vibrato_table
    ld e, a
    adc a, >music_vibrato_table
    sub a, e
    ld d, a

    ; get the value
    ld a, (de)

    ; vibrato amount == 0, do nothing
    or a, a
    jp z, music_update_vibrato_done

    ; invert value from table when counter is between 32 and 63
    bit 5, (ix + channel.effect1)
    jr z, mvu_no_invert

        ; vibrato amount is negative
        neg
        dec h

    mvu_no_invert:

        ; vibrato amount is positive
        add a, l
        ld l, a
        adc a, h
        sub a, l
        ld h, a

		jp music_update_vibrato_done


.endif