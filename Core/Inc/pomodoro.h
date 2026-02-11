#ifndef POMODORO_H
#define POMODORO_H

#include "stdint.h"

typedef enum{
    POMO_IDLE,
    POMO_WORK,
    POMO_BREAK,
    POMO_PAUSE
} PomoState_t;

void Pomo_Init(void);
void Pomo_Tick(void);
void Pomo_Btn(void);

PomoState_t Pomo_GetState(void);
uint32_t Pomo_GetTimeLeft(void);

#endif