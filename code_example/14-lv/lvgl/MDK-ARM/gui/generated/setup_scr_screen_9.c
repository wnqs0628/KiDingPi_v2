/*
* Copyright 2025 NXP
* NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "lvgl.h"
#include <stdio.h>
#include "gui_guider.h"
#include "events_init.h"
#include "widgets_init.h"
#include "custom.h"



void setup_scr_screen_9(lv_ui *ui)
{
	//Write codes screen_9
	ui->screen_9 = lv_obj_create(NULL);
	lv_obj_set_size(ui->screen_9, 240, 320);
	lv_obj_set_scrollbar_mode(ui->screen_9, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_9, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_9, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_9, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->screen_9, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_9_label_1
	ui->screen_9_label_1 = lv_label_create(ui->screen_9);
	lv_label_set_text(ui->screen_9_label_1, "关于作者的真心话——我在HBM社区待两年了，中间大事件确实不少，所以第一点我认为这个社区是有深层次的问题的，第二点，近期出现了某些人用我的历史取乐的事，我没想到有恶俗成这样的人，我希望不再见到有人到处发我的黑历史，第三点，我暑假结束就初三了，这一段时间内我将接触不到电子设备，所以这是准备永别了，即使HBM圈子令人烦心的事很多，我也认为他一定程度上给我带来了动力，这个项目是我最后一作了——万能骑手0628 2025/8/22 20:44");
	lv_label_set_long_mode(ui->screen_9_label_1, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->screen_9_label_1, 10, 2);
	lv_obj_set_size(ui->screen_9_label_1, 223, 289);

	//Write style for screen_9_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_9_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_9_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_9_label_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_9_label_1, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->screen_9_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->screen_9_label_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->screen_9_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_9_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_9_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_9_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_9_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_9_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_9_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_9_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_9_btn_1
	ui->screen_9_btn_1 = lv_btn_create(ui->screen_9);
	ui->screen_9_btn_1_label = lv_label_create(ui->screen_9_btn_1);
	lv_label_set_text(ui->screen_9_btn_1_label, "" LV_SYMBOL_RIGHT " ");
	lv_label_set_long_mode(ui->screen_9_btn_1_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->screen_9_btn_1_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->screen_9_btn_1, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->screen_9_btn_1_label, LV_PCT(100));
	lv_obj_set_pos(ui->screen_9_btn_1, 126, 293);
	lv_obj_set_size(ui->screen_9_btn_1, 85, 26);

	//Write style for screen_9_btn_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_9_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_9_btn_1, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->screen_9_btn_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_9_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_9_btn_1, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_9_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_9_btn_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_9_btn_1, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->screen_9_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_9_btn_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_9_btn_2
	ui->screen_9_btn_2 = lv_btn_create(ui->screen_9);
	ui->screen_9_btn_2_label = lv_label_create(ui->screen_9_btn_2);
	lv_label_set_text(ui->screen_9_btn_2_label, "" LV_SYMBOL_LEFT " ");
	lv_label_set_long_mode(ui->screen_9_btn_2_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->screen_9_btn_2_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->screen_9_btn_2, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->screen_9_btn_2_label, LV_PCT(100));
	lv_obj_set_pos(ui->screen_9_btn_2, 16, 293);
	lv_obj_set_size(ui->screen_9_btn_2, 85, 26);

	//Write style for screen_9_btn_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_9_btn_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_9_btn_2, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->screen_9_btn_2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_9_btn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_9_btn_2, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_9_btn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_9_btn_2, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_9_btn_2, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->screen_9_btn_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_9_btn_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//The custom code of screen_9.
	

	//Update current screen layout.
	lv_obj_update_layout(ui->screen_9);

	//Init events for screen.
	events_init_screen_9(ui);
}
