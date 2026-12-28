@ - YYYY5 - Nuzlocke run-over prompt and desk reset
EventScript_NuzlockeRunOverAsk::
	lockall
	msgbox gText_NuzlockeRunOverAsk, MSGBOX_YESNO
	compare VAR_RESULT, YES
	goto_if_eq EventScript_NuzlockeResetDesk
	callnative Nuzlocke_SoftReset
	releaseall
	end

EventScript_NuzlockeResetDesk::
	callnative Nuzlocke_ResetToSchoolDesk
	releaseall
	end
