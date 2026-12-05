
; banjo sound driver
; Joe Kennedy 2025

.include "../banjo_defines_wladx.inc"


.RAMSECTION "BANJO_OPNA_RHYTHM_RAM" APPENDTO "BANJO_RAM" FREE

	banjo_opna_rhythm_note_ons: db
    banjo_opna_rhythm_note_offs: db

.ENDS



.SECTION "BANJO_OPNA_RHYTHM" free

    .include "command_jump_table.inc"
    .include "init.inc"
    .include "note_on_off.inc"
    .include "update.inc"
    .include "volume_change.inc"

.ENDS