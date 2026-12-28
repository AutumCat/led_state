#include "app.h"
#include "OLED.h"
#include "key.h"

/**
 * @brief 应用层测试
 *
 */
void app_test(void)
{
/**
 * @brief 测试USART1打印
 */
#if (TURN_OFF)
    printf("print test\r\n");
    HAL_UART_Transmit(&huart1, (uint8_t *)"transmit test\r\n", 16, 100);

#endif

/**
 * @brief 测试OLED
 */
#if (TURN_OFF)
    OLED_Init();
    OLED_Printf(32, 16, OLED_8X16, "测试");
    OLED_DrawRectangle(31, 15, 34, 18, 0);
    OLED_Update();
#endif

/**
 * @brief 按键测试
 * 修改为状态机测试，该测试不再可用
 */
#if (TURN_OFF)

    OLED_Init();
    uint8_t key_state_temp[4] = {0};

    while (1)
    {
        for (int i = 0; i < 4; i++)
        {
            if (key_state[i])
            {
                key_state_temp[i] = 1;
            }
            else
            {
                key_state_temp[i] = 0;
            }
        }
        OLED_Printf(0, 0, OLED_8X16, "%d %d %d %d", key_state_temp[0], key_state_temp[1], key_state_temp[2], key_state_temp[3]);
        OLED_Printf(0, 16, OLED_8X16, "num:  %3d", NUM_test);
        OLED_Update();
    }
#endif
    /**
     * @brief PID 测试
     * 位置式PID
     *
     */
#if (TURN_OFF)
    /*定义变量*/
    float Target, Actual, Out;      // 目标值 ， 实际值 ， 输出值
    float KP = 0, KI = 0, KD = 0;   // 比例项 ， 积分项 ， 微分项
    float Error0, Error1, ErrorInt; // 本次误差 ， 上次误差 ，误差积分

    while (1)
    {
        /*输入一个目标值 */
        Target = 用户的一个输入;

        /*获取实际值*/
        Actual = 读取传感器（反馈值）;

        /*获取本次误差和上次误差*/
        Error0 = Target - Actual;
        Error1 = Error0;

        /*误差积分*/
        ErrorInt += Error0;

        /*PID计算 */
        Out = KP * Error0 + KI * ErrorInt + KD * (Error0 - Error1);

        /*输出限高*/
        if (Out > 上线)
        {
            Out = 上线;
        }
        else if (Out < 下线)
        {
            Out = 下线;
        }

        /*执行控制*/
        输出(Out);
    }

#endif

/**
 * @brief 低级状态机
 *
 */
#if (TURN_OFF)

    /**
     * @brief 测试按键状态机
     *
     */

    OLED_Init();
    while (1)
    {
        HAL_Delay(1000);
        key_scan();

        OLED_Printf(0, 0, OLED_8X16, "key:  %3d", key_state);
        OLED_Printf(0, 16, OLED_8X16, "num:  %3d", g_KeyFlag);
        OLED_Printf(0, 32, OLED_8X16, "time:  %3d", KEY_time);
        OLED_Update();
    }

#endif

/**
 * @brief 高级状态机
 * 江协科技
 */
#if (TURN_ON)
    key_test();

#endif
}
