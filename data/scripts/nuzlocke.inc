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
