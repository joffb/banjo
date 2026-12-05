
.include "../../music_driver/banjo_defines_wladx.inc"

.define INIT32 0x6f
.define H_TIMI 0xFD9F

.define CHAN_COUNT 16 

.MEMORYMAP
	SLOTSIZE $4000
	DEFAULTSLOT 0
	SLOT 0 $4000			; ROM slot 1.
	SLOT 1 $8000			; ROM slot 2
	SLOT 2 $C000			; RAM
.ENDME

.ROMBANKMAP
	BANKSTOTAL 2
	BANKSIZE $4000
	BANKS 2
.ENDRO

.RAMSECTION "Main Vars" bank 0 slot 2

	tic: db
	input_last: db
	input_pressed: db

	song_channels: INSTANCEOF channel CHAN_COUNT

.ENDS

.org 0x0000
.db "AB"
.dw init
.dw 0
.dw 0
.dw 0
.db 0,0,0,0,0,0

init:
	di
	im 1

	ld sp, 0xf100

    ; SCREEN1 - 32x24 text mode
    call INIT32

	call banjo_check_hardware


    ; default opna and opn ports
    ld a, OPN_REG_PORT_1
    ld (banjo_opn_port), a

    ld a, OPNA_REG_PORT_1
    ld (banjo_opna_port), a


	ld a, CHAN_COUNT
	ld l, BANJO_HAS_OPLL
	call banjo_init

	; get pointer in hl and loop mode on stack
	ld hl, cmajor_opna
	call banjo_play_song


	; set up vblank interrupt call
	ld hl, timi_hook
	ld de, H_TIMI
	ld bc, 4
	ldir

    ei

	wait_vblank:
	
		halt

		jr wait_vblank

	timi_hook:

		call banjo_update_song

		ret

.incdir "../../music_driver/banjo"
.include "banjo.asm"

.incdir "../../music_driver/ay"
.include "banjo_ay.asm"

.incdir "../../music_driver/opn"
.include "banjo_opn.asm"

.incdir "../../music_driver/opna"
.include "banjo_opna.asm"

.incdir "../../music_driver/opna_rhythm"
.include "banjo_opna_rhythm.asm"


.include "cmajor_opn.asm"
.include "cmajor_opna.asm"
.include "cmajor_ay.asm"
