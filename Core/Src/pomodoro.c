#include "pomodoro.h"
#include "main.h"
#include <stdint.h>


static PomoState_t _state;
static uint32_t _time_left;
static PomoState_t _state_before_pause;

void Pomo_Init(void){
    _state = POMO_IDLE;
}

void Pomo_Tick(void){
    if (_state == POMO_IDLE || _state == POMO_PAUSE){
        return;
    }
    if (_time_left > 0){
        _time_left--;
    }else{
        if (_state == POMO_WORK){
            _state = POMO_BREAK;
            _time_left = 5*60;    
        }else if (_state == POMO_BREAK){
            _state = POMO_IDLE;
        }
    }
}

void Pomo_Btn(void){
    switch(_state){
        case POMO_IDLE:
        _state = POMO_WORK;
        _time_left = 25*60;
        break;

        case POMO_WORK:
        _state_before_pause = POMO_WORK;
        _state = POMO_PAUSE;
        break;

        case POMO_BREAK:
        _state_before_pause = POMO_BREAK;
        _state = POMO_PAUSE;
        break;

        case POMO_PAUSE:
        if(_state_before_pause == POMO_WORK){
            _state = POMO_WORK;
        }else{
            _state = POMO_BREAK;
        }
        break;
    }
}

PomoState_t Pomo_GetState(void){
    return _state;
}

uint32_t Pomo_GetTimeLeft(void){
    return _time_left;
}