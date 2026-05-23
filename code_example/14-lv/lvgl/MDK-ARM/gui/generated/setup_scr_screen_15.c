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



void setup_scr_screen_15(lv_ui *ui)
{
	//Write codes screen_15
	ui->screen_15 = lv_obj_create(NULL);
	lv_obj_set_size(ui->screen_15, 240, 320);
	lv_obj_set_scrollbar_mode(ui->screen_15, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_15, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_15, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_15, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->screen_15, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_15_label_1
	ui->screen_15_label_1 = lv_label_create(ui->screen_15);
	lv_label_set_text(ui->screen_15_label_1, "2025/8/23\n“关于近期在HBM官方群的一些事，开始之前我先叠个甲，我以前确实也发过一些骇人图片，但是至少没有刷屏，没有太过扰乱秩序。首先为什么我会这么急，HBM现在到底为什么会变成这样，不止一个群在神权，我加入的每个HBM群都有神权，这让我几乎崩溃了");
	lv_label_set_long_mode(ui->screen_15_label_1, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->screen_15_label_1, 20, 18);
	lv_obj_set_size(ui->screen_15_label_1, 205, 231);

	//Write style for screen_15_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_15_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_15_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_15_label_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_15_label_1, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->screen_15_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->screen_15_label_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->screen_15_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_15_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_15_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_15_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_15_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_15_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_15_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_15_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_15_btn_1
	ui->screen_15_btn_1 = lv_btn_create(ui->screen_15);
	ui->screen_15_btn_1_label = lv_label_create(ui->screen_15_btn_1);
	lv_label_set_text(ui->screen_15_btn_1_label, "" LV_SYMBOL_LEFT " ");
	lv_label_set_long_mode(ui->screen_15_btn_1_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->screen_15_btn_1_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->screen_15_btn_1, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->screen_15_btn_1_label, LV_PCT(100));
	lv_obj_set_pos(ui->screen_15_btn_1, 10, 248);
	lv_obj_set_size(ui->screen_15_btn_1, 100, 50);

	//Write style for screen_15_btn_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_15_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_15_btn_1, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->screen_15_btn_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_15_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_15_btn_1, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_15_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_15_btn_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_15_btn_1, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->screen_15_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_15_btn_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_15_btn_2
	ui->screen_15_btn_2 = lv_btn_create(ui->screen_15);
	ui->screen_15_btn_2_label = lv_label_create(ui->screen_15_btn_2);
	lv_label_set_text(ui->screen_15_btn_2_label, "" LV_SYMBOL_RIGHT "");
	lv_label_set_long_mode(ui->screen_15_btn_2_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->screen_15_btn_2_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->screen_15_btn_2, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->screen_15_btn_2_label, LV_PCT(100));
	lv_obj_set_pos(ui->screen_15_btn_2, 125, 248);
	lv_obj_set_size(ui->screen_15_btn_2, 100, 50);

	//Write style for screen_15_btn_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_15_btn_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_15_btn_2, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->screen_15_btn_2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_15_btn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_15_btn_2, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_15_btn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_15_btn_2, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_15_btn_2, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->screen_15_btn_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_15_btn_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//The custom code of screen_15.
	

	//Update current screen layout.
	lv_obj_update_layout(ui->screen_15);

	//Init events for screen.
	events_init_screen_15(ui);
}
