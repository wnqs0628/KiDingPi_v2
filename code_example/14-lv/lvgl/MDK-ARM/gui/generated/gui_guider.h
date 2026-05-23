/*
* Copyright 2025 NXP
* NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#ifndef GUI_GUIDER_H
#define GUI_GUIDER_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

typedef struct
{
  
	lv_obj_t *screen;
	bool screen_del;
	lv_obj_t *screen_btn_1;
	lv_obj_t *screen_btn_1_label;
	lv_obj_t *screen_btn_2;
	lv_obj_t *screen_btn_2_label;
	lv_obj_t *screen_imgbtn_1;
	lv_obj_t *screen_imgbtn_1_label;
	lv_obj_t *screen_x78;
	lv_obj_t *screen_btn_3;
	lv_obj_t *screen_btn_3_label;
	lv_obj_t *screen_imgbtn_2;
	lv_obj_t *screen_imgbtn_2_label;
	lv_obj_t *screen_label_1;
	lv_obj_t *screen_btn_4;
	lv_obj_t *screen_btn_4_label;
	lv_obj_t *screen_1;
	bool screen_1_del;
	lv_obj_t *screen_1_imgbtn_1;
	lv_obj_t *screen_1_imgbtn_1_label;
	lv_obj_t *screen_1_label_1;
	lv_obj_t *screen_1_bar_1;
	lv_obj_t *screen_1_label_2;
	lv_obj_t *screen_2;
	bool screen_2_del;
	lv_obj_t *screen_2_imgbtn_1;
	lv_obj_t *screen_2_imgbtn_1_label;
	lv_obj_t *screen_2_label_1;
	lv_obj_t *screen_2_label_2;
	lv_obj_t *screen_2_bar_1;
	lv_obj_t *screen_3;
	bool screen_3_del;
	lv_obj_t *screen_3_imgbtn_1;
	lv_obj_t *screen_3_imgbtn_1_label;
	lv_obj_t *screen_3_label_1;
	lv_obj_t *screen_3_label_2;
	lv_obj_t *screen_3_bar_1;
	lv_obj_t *screen_4;
	bool screen_4_del;
	lv_obj_t *screen_4_imgbtn_1;
	lv_obj_t *screen_4_imgbtn_1_label;
	lv_obj_t *screen_4_label_1;
	lv_obj_t *screen_4_label_2;
	lv_obj_t *screen_4_bar_1;
	lv_obj_t *screen_5;
	bool screen_5_del;
	lv_obj_t *screen_5_btn_1;
	lv_obj_t *screen_5_btn_1_label;
	lv_obj_t *screen_5_btn_2;
	lv_obj_t *screen_5_btn_2_label;
	lv_obj_t *screen_5_imgbtn_1;
	lv_obj_t *screen_5_imgbtn_1_label;
	lv_obj_t *screen_5_x78;
	lv_obj_t *screen_5_imgbtn_2;
	lv_obj_t *screen_5_imgbtn_2_label;
	lv_obj_t *screen_5_label_1;
	lv_obj_t *screen_5_imgbtn_3;
	lv_obj_t *screen_5_imgbtn_3_label;
	lv_obj_t *screen_5_label_2;
	lv_obj_t *screen_5_imgbtn_4;
	lv_obj_t *screen_5_imgbtn_4_label;
	lv_obj_t *screen_5_label_3;
	lv_obj_t *screen_6;
	bool screen_6_del;
	lv_obj_t *screen_6_imgbtn_1;
	lv_obj_t *screen_6_imgbtn_1_label;
	lv_obj_t *screen_6_label_1;
	lv_obj_t *screen_6_label_2;
	lv_obj_t *screen_6_bar_1;
	lv_obj_t *screen_7;
	bool screen_7_del;
	lv_obj_t *screen_7_chart_1;
	lv_chart_series_t *screen_7_chart_1_0;
	lv_chart_series_t *screen_7_chart_1_1;
	lv_obj_t *screen_7_label_1;
	lv_obj_t *screen_7_label_2;
	lv_obj_t *screen_7_label_3;
	lv_obj_t *screen_7_label_4;
	lv_obj_t *screen_7_label_5;
	lv_obj_t *screen_7_label_6;
	lv_obj_t *screen_7_btn_1;
	lv_obj_t *screen_7_btn_1_label;
	lv_obj_t *screen_8;
	bool screen_8_del;
	lv_obj_t *screen_8_imgbtn_1;
	lv_obj_t *screen_8_imgbtn_1_label;
	lv_obj_t *screen_8_label_1;
	lv_obj_t *screen_8_btn_1;
	lv_obj_t *screen_8_btn_1_label;
	lv_obj_t *screen_9;
	bool screen_9_del;
	lv_obj_t *screen_9_label_1;
	lv_obj_t *screen_9_btn_1;
	lv_obj_t *screen_9_btn_1_label;
	lv_obj_t *screen_9_btn_2;
	lv_obj_t *screen_9_btn_2_label;
	lv_obj_t *screen_10;
	bool screen_10_del;
	lv_obj_t *screen_10_img_1;
	lv_obj_t *screen_10_label_1;
	lv_obj_t *screen_10_btn_1;
	lv_obj_t *screen_10_btn_1_label;
	lv_obj_t *screen_11;
	bool screen_11_del;
	lv_obj_t *screen_11_label_1;
	lv_obj_t *screen_11_btn_1;
	lv_obj_t *screen_11_btn_1_label;
	lv_obj_t *screen_11_btn_2;
	lv_obj_t *screen_11_btn_2_label;
	lv_obj_t *screen_12;
	bool screen_12_del;
	lv_obj_t *screen_12_label_1;
	lv_obj_t *screen_12_btn_1;
	lv_obj_t *screen_12_btn_1_label;
	lv_obj_t *screen_12_btn_2;
	lv_obj_t *screen_12_btn_2_label;
	lv_obj_t *screen_13;
	bool screen_13_del;
	lv_obj_t *screen_13_label_1;
	lv_obj_t *screen_13_btn_1;
	lv_obj_t *screen_13_btn_1_label;
	lv_obj_t *screen_13_btn_2;
	lv_obj_t *screen_13_btn_2_label;
	lv_obj_t *screen_14;
	bool screen_14_del;
	lv_obj_t *screen_14_label_1;
	lv_obj_t *screen_14_btn_1;
	lv_obj_t *screen_14_btn_1_label;
	lv_obj_t *screen_14_btn_2;
	lv_obj_t *screen_14_btn_2_label;
	lv_obj_t *screen_15;
	bool screen_15_del;
	lv_obj_t *screen_15_label_1;
	lv_obj_t *screen_15_btn_1;
	lv_obj_t *screen_15_btn_1_label;
	lv_obj_t *screen_15_btn_2;
	lv_obj_t *screen_15_btn_2_label;
	lv_obj_t *screen_16;
	bool screen_16_del;
	lv_obj_t *screen_16_label_1;
	lv_obj_t *screen_16_btn_1;
	lv_obj_t *screen_16_btn_1_label;
}lv_ui;

typedef void (*ui_setup_scr_t)(lv_ui * ui);

void ui_init_style(lv_style_t * style);

void ui_load_scr_animation(lv_ui *ui, lv_obj_t ** new_scr, bool new_scr_del, bool * old_scr_del, ui_setup_scr_t setup_scr,
                           lv_scr_load_anim_t anim_type, uint32_t time, uint32_t delay, bool is_clean, bool auto_del);

void ui_move_animation(void * var, int32_t duration, int32_t delay, int32_t x_end, int32_t y_end, lv_anim_path_cb_t path_cb,
                       uint16_t repeat_cnt, uint32_t repeat_delay, uint32_t playback_time, uint32_t playback_delay,
                       lv_anim_start_cb_t start_cb, lv_anim_ready_cb_t ready_cb, lv_anim_deleted_cb_t deleted_cb);

void ui_scale_animation(void * var, int32_t duration, int32_t delay, int32_t width, int32_t height, lv_anim_path_cb_t path_cb,
                        uint16_t repeat_cnt, uint32_t repeat_delay, uint32_t playback_time, uint32_t playback_delay,
                        lv_anim_start_cb_t start_cb, lv_anim_ready_cb_t ready_cb, lv_anim_deleted_cb_t deleted_cb);

void ui_img_zoom_animation(void * var, int32_t duration, int32_t delay, int32_t zoom, lv_anim_path_cb_t path_cb,
                           uint16_t repeat_cnt, uint32_t repeat_delay, uint32_t playback_time, uint32_t playback_delay,
                           lv_anim_start_cb_t start_cb, lv_anim_ready_cb_t ready_cb, lv_anim_deleted_cb_t deleted_cb);

void ui_img_rotate_animation(void * var, int32_t duration, int32_t delay, lv_coord_t x, lv_coord_t y, int32_t rotate,
                   lv_anim_path_cb_t path_cb, uint16_t repeat_cnt, uint32_t repeat_delay, uint32_t playback_time,
                   uint32_t playback_delay, lv_anim_start_cb_t start_cb, lv_anim_ready_cb_t ready_cb, lv_anim_deleted_cb_t deleted_cb);

void init_scr_del_flag(lv_ui *ui);

void setup_ui(lv_ui *ui);


extern lv_ui guider_ui;


void setup_scr_screen(lv_ui *ui);
void setup_scr_screen_1(lv_ui *ui);
void setup_scr_screen_2(lv_ui *ui);
void setup_scr_screen_3(lv_ui *ui);
void setup_scr_screen_4(lv_ui *ui);
void setup_scr_screen_5(lv_ui *ui);
void setup_scr_screen_6(lv_ui *ui);
void setup_scr_screen_7(lv_ui *ui);
void setup_scr_screen_8(lv_ui *ui);
void setup_scr_screen_9(lv_ui *ui);
void setup_scr_screen_10(lv_ui *ui);
void setup_scr_screen_11(lv_ui *ui);
void setup_scr_screen_12(lv_ui *ui);
void setup_scr_screen_13(lv_ui *ui);
void setup_scr_screen_14(lv_ui *ui);
void setup_scr_screen_15(lv_ui *ui);
void setup_scr_screen_16(lv_ui *ui);
LV_IMG_DECLARE(_b_ee62dbcb6f9aa89c595146b094ba696b_alpha_77x80);
LV_IMG_DECLARE(_b_ee62dbcb6f9aa89c595146b094ba696b_alpha_77x80);
LV_IMG_DECLARE(_b_47ac4e81e7d1fcc84b10883a107949d3_alpha_80x80);
LV_IMG_DECLARE(_b_6d2e74b6d9ea98fe4a6ed743154fc612_alpha_47x43);
LV_IMG_DECLARE(_b_6d2e74b6d9ea98fe4a6ed743154fc612_alpha_47x43);
LV_IMG_DECLARE(_b_8604b8f4a508943ebbab1c7dbf40e5bd_alpha_57x55);
LV_IMG_DECLARE(_b_8604b8f4a508943ebbab1c7dbf40e5bd_alpha_57x55);
LV_IMG_DECLARE(_b_1317f0b84f4872c0a44f24ed9336c536_alpha_57x55);
LV_IMG_DECLARE(_b_1317f0b84f4872c0a44f24ed9336c536_alpha_57x55);
LV_IMG_DECLARE(_b_fd0573defd805dd4971089bf960750bd_alpha_57x55);
LV_IMG_DECLARE(_b_fd0573defd805dd4971089bf960750bd_alpha_57x55);
LV_IMG_DECLARE(_b_6d2e74b6d9ea98fe4a6ed743154fc612_alpha_77x80);
LV_IMG_DECLARE(_b_6d2e74b6d9ea98fe4a6ed743154fc612_alpha_77x80);
LV_IMG_DECLARE(_b_8604b8f4a508943ebbab1c7dbf40e5bd_alpha_76x80);
LV_IMG_DECLARE(_b_8604b8f4a508943ebbab1c7dbf40e5bd_alpha_76x80);
LV_IMG_DECLARE(_b_1317f0b84f4872c0a44f24ed9336c536_alpha_80x81);
LV_IMG_DECLARE(_b_1317f0b84f4872c0a44f24ed9336c536_alpha_80x81);
LV_IMG_DECLARE(_b_fd0573defd805dd4971089bf960750bd_alpha_73x77);
LV_IMG_DECLARE(_b_ee62dbcb6f9aa89c595146b094ba696b_alpha_57x55);
LV_IMG_DECLARE(_b_ee62dbcb6f9aa89c595146b094ba696b_alpha_57x55);
LV_IMG_DECLARE(_b_47ac4e81e7d1fcc84b10883a107949d3_alpha_72x75);
LV_IMG_DECLARE(_b_47ac4e81e7d1fcc84b10883a107949d3_alpha_72x75);
LV_IMG_DECLARE(_b_47ac4e81e7d1fcc84b10883a107949d3_alpha_87x89);

LV_FONT_DECLARE(lv_font_montserratMedium_16)
LV_FONT_DECLARE(lv_font_montserratMedium_12)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_16)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_12)


#ifdef __cplusplus
}
#endif
#endif
