#include "key.h"

#if 0
// 初始化按键状态数组
bool key_state[4] = {false, false, false, false};
// 初始化按键消抖结构体
KEY_STATE_AND_TIME KEY_TIME =
    {
        .last_time = 0,
        .now_time = 0,
};

// 初始化按键测试变量
int NUM_test = 0;

/**
 * @brief 按键中断服务函数
 *
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    // 记录当前时间
    KEY_TIME.now_time = TIM4->CNT;
    if ((uint16_t)(KEY_TIME.now_time - KEY_TIME.last_time) > 200)
    {
        switch (GPIO_Pin)
        {
        case GPIO_PIN_0:
            NUM_test++;
            key_state[KEY_NUM_0] = !key_state[KEY_NUM_0];
            break;
        case GPIO_PIN_7:
            NUM_test--;
            key_state[KEY_NUM_1] = !key_state[KEY_NUM_1];
            break;
        case GPIO_PIN_6:
            NUM_test += 10;
            key_state[KEY_NUM_2] = !key_state[KEY_NUM_2];
            break;
        case GPIO_PIN_5:
            NUM_test -= 10;
            key_state[KEY_NUM_3] = !key_state[KEY_NUM_3];
            break;
        default:
            break;
        }
    }
    // 更新上一次时间
    KEY_TIME.last_time = KEY_TIME.now_time;
}
#endif

#if key_state_test_1
/**
 * @brief 按键状态机测试
 *
 */

KEY_STATE key_state = KEY_STATE_CHECK; // 初始化按键状态为检查状态

uint8_t g_KeyFlag = 0; // 按键标志位

uint8_t KEY = 1; // 0:按下 1:释放

uint8_t KEY_time = 0; // 按键按下时间

/**
 * @brief 单个按键检测事件
 * 使用状态机方式，扫描单个按键，扫描周期为10ms，10ms刚好跳过抖动。
 *
 */
void key_scan(void)
{
    switch (key_state)
    {
    // 按键未按下的状态，此时判断Key的值
    case KEY_STATE_CHECK:
        if (!KEY)
        {
            key_state = KEY_STATE_PRESS; // 按键按下状态，切换到按下状态机
        }
        break;

    // 按键按下状态，此时判断Key的值
    case KEY_STATE_PRESS:
        if (!KEY)
        {
            key_state = KEY_STATE_RELEASE; // 按键释放状态，切换到释放状态机
            g_KeyFlag = 1;                 // 按键有效值 设置 为1
            KEY_time++;                    // 按键按下时间增加
        }
        else
        {
            key_state = KEY_STATE_CHECK; // 返回上一个状态
        }
        break;

    case KEY_STATE_RELEASE:
        if (KEY)
        {
            key_state = KEY_STATE_CHECK; // 返回上一个状态
            g_KeyFlag = 0;               // 按键有效值 设置 为0
        }
        break;

    default:
        break;
    }
}

/**
 * @brief 按键中断服务函数
 *
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_0)
    {
        KEY = !KEY;
    }
    else if (GPIO_Pin == GPIO_PIN_7)
    {
        KEY = !KEY;
    }
    else if (GPIO_Pin == GPIO_PIN_6)
    {
        KEY = !KEY;
    }
    else if (GPIO_Pin == GPIO_PIN_5)
    {
        KEY = !KEY;
    }
    else
    {
        return;
    }
}
#endif

/**
 * @brief 按键状态机测试
 *用的是普通输入模式的io引脚
 */
#if key_state_test_2
#include "tim.h"

uint8_t key_flag = 0;

// 获取按键状态
uint8_t get_key_state(void)
{
    uint8_t temp = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
    if (temp == ON)
    {
        return ON;
    }
    return OFF;
}

// 检查按键是否按下
void key_tick(void)
{
    static uint8_t key_state_now = OFF;
    static uint8_t key_state_last = OFF;
    static uint8_t count;
    static uint8_t S;
    static uint16_t time;

    count++;
    if (time > 0)
    {
        time--;
    }

    if (count >= 20)
    {
        count = 0;
        key_state_last = key_state_now;
        key_state_now = get_key_state();

        if (key_state_now == ON)
        {
            // HOLD = 1
            key_flag |= HOLD;
        }
        else
        {
            // HOLD = 0
            key_flag &= ~HOLD;
        }

        if (key_state_now == ON && key_state_last == OFF)
        {
            // 这次是按键按下，上次是按键松开
            // DOWN = 1
            key_flag |= DOWN;
        }
        if (key_state_now == OFF && key_state_last == ON)
        {
            // 这次是按键松开，上次是按键按下
            // UP = 1
            key_flag |= UP;
        }

        if (S == 0)
        {
            if (key_state_now == ON)
            {
                time = key_time_long;
                S = 1;
            }
        }
        else if (S == 1)
        {

            if (key_state_now == OFF)
            {
                time = key_time_double;
                S = 2;
            }

            else if (time == 0)
            {
                time = key_time_repeat;
                // LONG
                key_flag |= LONG_PRESS;

                S = 4;
            }
        }
        else if (S == 2)
        {
            if (key_state_now == ON)
            {
                // DOUBLE
                key_flag |= DOUBLE_CLICK;
                S = 3;
            }
            else if (time == 0)
            {
                // SINGLE
                key_flag |= SINGLE;

                S = 0;
            }
        }
        else if (S == 3)
        {
            if (key_state_now == OFF)
            {
                S = 0;
            }
        }
        else if (S == 4)
        {

            if (key_state_now == OFF)
            {
                S = 0;
            }
            else if (time == 0)
            {
                time = 100;
                // REPEAT
                key_flag |= REPEAT;
                S = 4;
            }
        }
    }
}

// 检查标志位
uint8_t key_Check(uint8_t key_Flag)
{
    if (key_flag & key_Flag)
    {
        if (key_Flag != HOLD)
        {
            key_flag &= ~key_Flag;
        }
        return 1;
    }
    return 0;
}

uint8_t num1 = 0;
uint8_t num2 = 0;
#include "oled.h"
void key_test(void)
{
    // 开启定时器中断，周期为1ms
    HAL_TIM_Base_Start_IT(&htim1);
    OLED_Init();

    while (1)
    {
        // /*示例1*/
        // if (key_Check(HOLD))
        // {
        //     num1 = 1;
        // }
        // else
        // {
        //     num1 = 0;
        // }

        // /*示例2*/
        // if (key_Check(DOWN))
        // {
        //     num1++;
        // }
        // else if (key_Check(UP))
        // {
        //     num2++;
        // }

        // /*示例3*/
        // if (key_Check(SINGLE))
        // {
        //     num1++;
        // }

        // if (key_Check(DOUBLE_CLICK))
        // {
        //     num2++;
        // }
        // if (key_Check(LONG_PRESS))
        // {
        //     num2 += 10;
        // }

        /*示例4*/
        if (key_Check(REPEAT) || key_Check(SINGLE))
        {
            num1++;
        }

        OLED_Printf(0, 0, OLED_8X16, "key:  %3d", num1);
        OLED_Printf(0, 16, OLED_8X16, "num:  %3d", num2);
        OLED_Update();
    }
}

// 定时器的回调函数
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM1)
    {
        key_tick();
    }
}
#endif
