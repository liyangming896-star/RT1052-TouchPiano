/**
  ******************************************************************************
  * @file    piano_keyboard.h
  * @author
  * @version V1.0
  * @date    2026-03-17
  * @brief   MIDI钢琴键盘头文件
  ******************************************************************************
  */

#ifndef __PIANO_KEYBOARD_H
#define __PIANO_KEYBOARD_H

#include "fsl_common.h"
#include "./lcd/bsp_lcd.h"

/*******************************************************************************
 * 钢琴键盘配置
 ******************************************************************************/
/* 屏幕尺寸 (5寸屏 800x480) */
#define PIANO_SCREEN_WIDTH      800
#define PIANO_SCREEN_HEIGHT     480

/* 键盘区域定义 */
#define PIANO_START_Y           80      /* 键盘起始Y坐标（留出顶部空间显示标题） */
#define PIANO_KEY_HEIGHT        350     /* 白键高度 */

/* 白键定义 - 7个白键 */
#define WHITE_KEY_COUNT         7
#define WHITE_KEY_WIDTH         (PIANO_SCREEN_WIDTH / WHITE_KEY_COUNT)  /* 约114像素 */

/* 黑键定义 - 5个黑键 */
#define BLACK_KEY_COUNT         5
#define BLACK_KEY_WIDTH         ((WHITE_KEY_WIDTH * 60) / 100)          /* 白键宽度的60%，约68像素 */
#define BLACK_KEY_HEIGHT        ((PIANO_KEY_HEIGHT * 60) / 100)         /* 白键高度的60%，约210像素 */

/*******************************************************************************
 * 音符定义 (MIDI音符编号)
 * 定义一个八度：C4 (60) 到 B4 (71)
 ******************************************************************************/
typedef enum
{
    NOTE_C4  = 60,  /* 中央C */
    NOTE_CS4 = 61,  /* C# */
    NOTE_D4  = 62,  /* D */
    NOTE_DS4 = 63,  /* D# */
    NOTE_E4  = 64,  /* E */
    NOTE_F4  = 65,  /* F */
    NOTE_FS4 = 66,  /* F# */
    NOTE_G4  = 67,  /* G */
    NOTE_GS4 = 68,  /* G# */
    NOTE_A4  = 69,  /* A */
    NOTE_AS4 = 70,  /* A# */
    NOTE_B4  = 71,  /* B */
} MIDI_Note_t;

/*******************************************************************************
 * 按键状态定义
 ******************************************************************************/
typedef enum
{
    KEY_STATE_RELEASED = 0,
    KEY_STATE_PRESSED
} KeyState_t;

/*******************************************************************************
 * 按键结构体定义
 ******************************************************************************/
typedef struct
{
    uint16_t    start_x;        /* 按键左边界 */
    uint16_t    start_y;        /* 按键上边界 */
    uint16_t    end_x;          /* 按键右边界 */
    uint16_t    end_y;          /* 按键下边界 */
    uint8_t     note;           /* MIDI音符编号 */
    uint8_t     is_white;       /* 是否为白键（1=白键，0=黑键） */
    KeyState_t  state;          /* 按键状态 */
    uint8_t     touch_id;       /* 触摸点ID（用于多点触控） */
} PianoKey_t;

/*******************************************************************************
 * 全局变量声明
 ******************************************************************************/
extern PianoKey_t white_keys[WHITE_KEY_COUNT];  /* 白键数组 */
extern PianoKey_t black_keys[BLACK_KEY_COUNT];  /* 黑键数组 */

/*******************************************************************************
 * API函数声明
 ******************************************************************************/

/**
 * @brief  初始化钢琴键盘
 * @param  无
 * @retval 无
 */
void Piano_Init(void);

/**
 * @brief  绘制整个钢琴键盘
 * @param  无
 * @retval 无
 */
void Piano_DrawKeyboard(void);

/**
 * @brief  绘制单个白键
 * @param  key_index: 白键索引 (0-6)
 * @param  is_pressed: 是否按下
 * @retval 无
 */
void Piano_DrawWhiteKey(uint8_t key_index, uint8_t is_pressed);

/**
 * @brief  绘制单个黑键
 * @param  key_index: 黑键索引 (0-4)
 * @param  is_pressed: 是否按下
 * @retval 无
 */
void Piano_DrawBlackKey(uint8_t key_index, uint8_t is_pressed);

/**
 * @brief  根据坐标查找被按下的键
 * @param  x: X坐标
 * @param  y: Y坐标
 * @retval 返回按键指针，未找到返回NULL
 */
PianoKey_t* Piano_FindKeyByCoord(uint16_t x, uint16_t y);

/**
 * @brief  处理按键按下事件
 * @param  x: X坐标
 * @param  y: Y坐标
 * @retval 按下的音符编号，未找到返回0xFF
 */
uint8_t Piano_KeyPressed(uint16_t x, uint16_t y);

/**
 * @brief  处理按键释放事件
 * @param  x: X坐标
 * @param  y: Y坐标
 * @retval 释放的音符编号，未找到返回0xFF
 */
uint8_t Piano_KeyReleased(uint16_t x, uint16_t y);

/**
 * @brief  发送MIDI音符到串口
 * @param  note: 音符编号
 * @param  velocity: 力度 (0-127, 0表示松开)
 * @retval 无
 */
void Piano_SendMidiNote(uint8_t note, uint8_t velocity);

/**
 * @brief  通过串口发送音符开消息
 * @param  note: 音符编号
 * @param  velocity: 力度 (1-127)
 * @retval 无
 */
void Piano_NoteOn(uint8_t note, uint8_t velocity);

/**
 * @brief  通过串口发送音符关消息
 * @param  note: 音符编号
 * @retval 无
 */
void Piano_NoteOff(uint8_t note);

#endif /* __PIANO_KEYBOARD_H */
