/**
  ******************************************************************************
  * @file    piano_keyboard.c
  * @author
  * @version V1.0
  * @date    2026-03-17
  * @brief   MIDI钢琴键盘显示和触摸处理
  ******************************************************************************
  */

#include "./piano/piano_keyboard.h"
#include <stdio.h>
#include "fsl_debug_console.h"
#include "fsl_lpuart.h"
#include "board.h"

/*******************************************************************************
 * 全局变量定义
 ******************************************************************************/
PianoKey_t white_keys[WHITE_KEY_COUNT];
PianoKey_t black_keys[BLACK_KEY_COUNT];

/* 音符名称（调试用） */
static const char* note_names[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};

/*******************************************************************************
 * 本地函数声明
 ******************************************************************************/
static void Piano_InitWhiteKeys(void);
static void Piano_InitBlackKeys(void);

/*******************************************************************************
 * 函数实现
 ******************************************************************************/

/**
 * @brief  初始化钢琴键盘
 * @param  无
 * @retval 无
 */
void Piano_Init(void)
{
    /* 初始化白键和黑键的参数 */
    Piano_InitWhiteKeys();
    Piano_InitBlackKeys();

    /* 绘制初始键盘 */
    Piano_DrawKeyboard();
}

/**
 * @brief  初始化白键参数
 * @param  无
 * @retval 无
 */
static void Piano_InitWhiteKeys(void)
{
    /* 7个白键：C, D, E, F, G, A, B */
    uint8_t white_notes[WHITE_KEY_COUNT] = {NOTE_C4, NOTE_D4, NOTE_E4, NOTE_F4, NOTE_G4, NOTE_A4, NOTE_B4};

    for (uint8_t i = 0; i < WHITE_KEY_COUNT; i++)
    {
        white_keys[i].start_x   = i * WHITE_KEY_WIDTH;
        white_keys[i].start_y   = PIANO_START_Y;
        white_keys[i].end_x     = white_keys[i].start_x + WHITE_KEY_WIDTH - 1;
        white_keys[i].end_y     = PIANO_START_Y + PIANO_KEY_HEIGHT - 1;
        white_keys[i].note      = white_notes[i];
        white_keys[i].is_white  = 1;
        white_keys[i].state     = KEY_STATE_RELEASED;
        white_keys[i].touch_id  = 0xFF;
    }
}

/**
 * @brief  初始化黑键参数
 * @param  无
 * @retval 无
 */
static void Piano_InitBlackKeys(void)
{
    /* 5个黑键：C#, D#, F#, G#, A# */
    /* 黑键位置：位于白键之间，每个占两个白键宽度的中间位置 */
    uint8_t black_notes[BLACK_KEY_COUNT] = {NOTE_CS4, NOTE_DS4, NOTE_FS4, NOTE_GS4, NOTE_AS4};

    /* 黑键的X位置偏移（相对于屏幕左边缘） */
    /* C#位于C和D之间，D#位于D和E之间，F#位于F和G之间，以此类推 */
    uint8_t black_key_positions[BLACK_KEY_COUNT] = {0, 1, 3, 4, 5}; /* 表示位于哪两个白键之间 */

    for (uint8_t i = 0; i < BLACK_KEY_COUNT; i++)
    {
        /* 黑键位于两个白键之间 */
        uint16_t pos = black_key_positions[i];
        uint16_t center_x = (pos + 1) * WHITE_KEY_WIDTH;

        black_keys[i].start_x   = center_x - (BLACK_KEY_WIDTH / 2);
        black_keys[i].start_y   = PIANO_START_Y;
        black_keys[i].end_x     = black_keys[i].start_x + BLACK_KEY_WIDTH - 1;
        black_keys[i].end_y     = PIANO_START_Y + BLACK_KEY_HEIGHT - 1;
        black_keys[i].note      = black_notes[i];
        black_keys[i].is_white  = 0;
        black_keys[i].state     = KEY_STATE_RELEASED;
        black_keys[i].touch_id  = 0xFF;
    }
}

/**
 * @brief  绘制整个钢琴键盘
 * @param  无
 * @retval 无
 */
void Piano_DrawKeyboard(void)
{
    /* 先清屏 */
    LCD_Clear(CL_WHITE);

    /* 绘制顶部标题区域 */
    LCD_SetColors(CL_BLACK, CL_WHITE);

    /* 先绘制所有白键（作为底层） */
    for (uint8_t i = 0; i < WHITE_KEY_COUNT; i++)
    {
        Piano_DrawWhiteKey(i, 0);
    }

    /* 再绘制黑键（覆盖在白键上面） */
    for (uint8_t i = 0; i < BLACK_KEY_COUNT; i++)
    {
        Piano_DrawBlackKey(i, 0);
    }
}

/**
 * @brief  绘制单个白键
 * @param  key_index: 白键索引 (0-6)
 * @param  is_pressed: 是否按下 (0=松开, 1=按下)
 * @retval 无
 */
void Piano_DrawWhiteKey(uint8_t key_index, uint8_t is_pressed)
{
    if (key_index >= WHITE_KEY_COUNT) return;

    PianoKey_t* key = &white_keys[key_index];
    uint16_t width = key->end_x - key->start_x + 1;
    uint16_t height = key->end_y - key->start_y + 1;

    if (is_pressed)
    {
        /* 按下状态：填充浅灰色 */
        LCD_SetColors(CL_GREY2, CL_GREY2);
        LCD_DrawFullRect(key->start_x, key->start_y, width, height);

        /* 绘制按下效果的边框（内阴影） */
        LCD_SetColors(CL_GREY, CL_GREY);
        LCD_DrawRect(key->start_x + 2, key->start_y + 2, width - 4, height - 4);
    }
    else
    {
        /* 松开状态：白色填充 */
        LCD_SetColors(CL_WHITE, CL_WHITE);
        LCD_DrawFullRect(key->start_x, key->start_y, width, height);
    }

    /* 绘制黑边框 */
    LCD_SetColors(CL_BLACK, CL_BLACK);
    LCD_DrawRect(key->start_x, key->start_y, width, height);
}

/**
 * @brief  绘制单个黑键
 * @param  key_index: 黑键索引 (0-4)
 * @param  is_pressed: 是否按下 (0=松开, 1=按下)
 * @retval 无
 */
void Piano_DrawBlackKey(uint8_t key_index, uint8_t is_pressed)
{
    if (key_index >= BLACK_KEY_COUNT) return;

    PianoKey_t* key = &black_keys[key_index];
    uint16_t width = key->end_x - key->start_x + 1;
    uint16_t height = key->end_y - key->start_y + 1;

    if (is_pressed)
    {
        /* 按下状态：深灰色 */
        LCD_SetColors(CL_GREY, CL_GREY);
        LCD_DrawFullRect(key->start_x, key->start_y, width, height);
    }
    else
    {
        /* 松开状态：纯黑色 */
        LCD_SetColors(CL_BLACK, CL_BLACK);
        LCD_DrawFullRect(key->start_x, key->start_y, width, height);
    }

    /* 绘制边框 */
    LCD_SetColors(CL_GREY1, CL_GREY1);
    LCD_DrawRect(key->start_x, key->start_y, width, height);
}

/**
 * @brief  根据坐标查找被按下的键
 * @param  x: X坐标
 * @param  y: Y坐标
 * @retval 返回按键指针，未找到返回NULL
 */
PianoKey_t* Piano_FindKeyByCoord(uint16_t x, uint16_t y)
{
    /* 先检查是否在键盘区域内 */
    if (y < PIANO_START_Y || y >= PIANO_START_Y + PIANO_KEY_HEIGHT)
    {
        return NULL;
    }

    /* 优先检查黑键（因为黑键在上面） */
    if (y < PIANO_START_Y + BLACK_KEY_HEIGHT)
    {
        for (uint8_t i = 0; i < BLACK_KEY_COUNT; i++)
        {
            if (x >= black_keys[i].start_x && x <= black_keys[i].end_x)
            {
                return &black_keys[i];
            }
        }
    }

    /* 再检查白键 */
    for (uint8_t i = 0; i < WHITE_KEY_COUNT; i++)
    {
        if (x >= white_keys[i].start_x && x <= white_keys[i].end_x)
        {
            return &white_keys[i];
        }
    }

    return NULL;
}

/**
 * @brief  处理按键按下事件
 * @param  x: X坐标
 * @param  y: Y坐标
 * @retval 按下的音符编号，未找到返回0xFF
 */
uint8_t Piano_KeyPressed(uint16_t x, uint16_t y)
{
    PianoKey_t* key = Piano_FindKeyByCoord(x, y);

    if (key != NULL && key->state == KEY_STATE_RELEASED)
    {
        key->state = KEY_STATE_PRESSED;

        /* 重绘按键 */
        if (key->is_white)
        {
            /* 找到白键索引 */
            uint8_t index = (key - white_keys);
            Piano_DrawWhiteKey(index, 1);
        }
        else
        {
            /* 找到黑键索引 */
            uint8_t index = (key - black_keys);
            Piano_DrawBlackKey(index, 1);
        }

        /* 发送音符开消息 */
        Piano_NoteOn(key->note, 100); /* 默认力度100 */

        return key->note;
    }

    return 0xFF;
}

/**
 * @brief  处理按键释放事件
 * @param  x: X坐标
 * @param  y: Y坐标
 * @retval 释放的音符编号，未找到返回0xFF
 */
uint8_t Piano_KeyReleased(uint16_t x, uint16_t y)
{
    PianoKey_t* key = Piano_FindKeyByCoord(x, y);

    if (key != NULL && key->state == KEY_STATE_PRESSED)
    {
        key->state = KEY_STATE_RELEASED;

        /* 重绘按键 */
        if (key->is_white)
        {
            uint8_t index = (key - white_keys);
            Piano_DrawWhiteKey(index, 0);
        }
        else
        {
            uint8_t index = (key - black_keys);
            Piano_DrawBlackKey(index, 0);
        }

        /* 发送音符关消息 */
        Piano_NoteOff(key->note);

        return key->note;
    }

    return 0xFF;
}

/**
 * @brief  发送MIDI音符到串口
 * @param  note: 音符编号
 * @param  velocity: 力度 (0-127, 0表示松开)
 * @retval 无
 */
void Piano_SendMidiNote(uint8_t note, uint8_t velocity)
{
    /* STM32 USB MIDI 协议格式:
     * 字节0: 命令 (0x90=Note On, 0x80=Note Off)
     * 字节1: 音符编号 (0-127)
     * 字节2: 力度 (0-127)
     * 字节3: 校验和 = 字节0 ^ 字节1 ^ 字节2
     */

    uint8_t tx_data[4];

    if (velocity > 0) {
        tx_data[0] = 0x90;      /* Note On */
    } else {
        tx_data[0] = 0x80;      /* Note Off */
    }
    tx_data[1] = note;          /* 音符编号 */
    tx_data[2] = velocity;      /* 力度 */
    tx_data[3] = tx_data[0] ^ tx_data[1] ^ tx_data[2];  /* 校验和 */

    /* 通过LPUART1发送给STM32 (使用阻塞方式确保数据完整发送) */
    LPUART_WriteBlocking(LPUART1, tx_data, 4);

    /* 调试输出 */
    //PRINTF("MIDI Note: %s, Velocity: %d\r\n", note_names[note - 60], velocity);
}

/**
 * @brief  通过串口发送音符开消息
 * @param  note: 音符编号
 * @param  velocity: 力度 (1-127)
 * @retval 无
 */
void Piano_NoteOn(uint8_t note, uint8_t velocity)
{
    if (velocity > 127) velocity = 127;
    Piano_SendMidiNote(note, velocity);
}

/**
 * @brief  通过串口发送音符关消息
 * @param  note: 音符编号
 * @retval 无
 */
void Piano_NoteOff(uint8_t note)
{
    Piano_SendMidiNote(note, 0);
}

/* ------------------------------------------end of file---------------------------------------- */
