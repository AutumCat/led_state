#ifndef __KEY_H__
#define __KEY_H__
#include "main.h"
#include <stdbool.h>

#define key_state_test_1 0
#define key_state_test_2 1

#if key_state_test_1
typedef enum
{
    KEY_STATE_CHECK = 0,
    KEY_STATE_PRESS = 1,
    KEY_STATE_RELEASE = 2,
} KEY_STATE;

extern KEY_STATE key_state;

extern uint8_t g_KeyFlag;

extern uint8_t KEY_time;

void key_scan(void);
#endif

#if key_state_test_2

/**
 * @brief 按键状态
 * 0: 按键按住不放（在定时器里判断）-------HOLD
 * 1： 按键按下-------DOWN
 * 2： 按键松开-------UP
 * 3: 单机-------SINGLE
 * 4: 双击-------DOUBLE_CLICK
 * 5: 长按-------LONG_PRESS
 * 6: 重复（在长按的基础上，每隔一段时间执行一次操作）-------REPEAT
 *
 */
#define ON 0
#define OFF 1

#define HOLD 0x01
#define DOWN 0x02
#define UP 0x04
#define SINGLE 0x08
#define DOUBLE_CLICK 0x10
#define LONG_PRESS 0x20
#define REPEAT 0x40

#define key_time_double 200
#define key_time_long 1000
#define key_time_repeat 100

extern uint8_t key_flag;
extern uint8_t num1;
extern uint8_t num2;

// 声明函数
uint8_t key_Check(uint8_t key_Flag);

void key_tick(void);

void key_test(void);

#endif
#endif
