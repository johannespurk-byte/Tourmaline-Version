#ifndef GUARD_TOURMALINE_AUTOPILOT_H
#define GUARD_TOURMALINE_AUTOPILOT_H

#ifdef TOURMALINE_AUTOPILOT
void Autopilot_Frame(void);
void Autopilot_NewGame(void);
void Autopilot_StartProfessorScene(void);
bool32 Autopilot_InMainMenu(void);
bool32 Autopilot_InBuilder(void);
u32 Autopilot_ProfStep(void);
#endif

#endif // GUARD_TOURMALINE_AUTOPILOT_H
