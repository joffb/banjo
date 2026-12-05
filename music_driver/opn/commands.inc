
; bc : events and flags (preserve these!)
; de : instruction pointer (preserve this!)
mpnl_opn_pan:

	; check if the channel is muted and skip command if it is
	bit CHAN_FLAG_BIT_MUTED, c
	jp nz, mpnl_command_done

		; get pan value
		ld a, (de)
		ld l, a

		; get alg/fb register value
		ld a, (ix + channel.gp1)
		and a, 0x3f
		or a, l
		ld l, a

		ld h, 0xb4
		call banjo_opn_write_auto

		jp mpnl_command_done


; bc : events and flags (preserve these!)
; de : instruction pointer (preserve this!)
mpnl_opn_lfo:

	; check if the channel is muted and skip command if it is
	bit CHAN_FLAG_BIT_MUTED, c
	jp nz, mpnl_command_done

		; get lfo value
		ld a, (de)
		and a, 0x1f

		ld h, 0x22
		ld l, a
		call banjo_opn_write

		jp mpnl_command_done