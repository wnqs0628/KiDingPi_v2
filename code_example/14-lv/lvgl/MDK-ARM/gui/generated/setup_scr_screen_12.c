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



void setup_scr_screen_12(lv_ui *ui)
{
	//Write codes screen_12
	ui->screen_12 = lv_obj_create(NULL);
	lv_obj_set_size(ui->screen_12, 240, 320);
	lv_obj_set_scrollbar_mode(ui->screen_12, LV_SCROLLBAR_MODE_OFF);

	//Write style for screen_12, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_12, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_12, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->screen_12, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_12_label_1
	ui->screen_12_label_1 = lv_label_create(ui->screen_12);
	lv_label_set_text(ui->screen_12_label_1, "2025/7/5\n趁着暑假开始，0628加紧画出了鸡丁派2，该板卡虽说还是STM32F103RC，却加入了大量板载器件，包括新增串口，CAN，ESP01接口，SD卡，AT24C32,W25Q128......这一版的实用性被拉到了顶，可惜cortex-m3的限制，没能做到最强性能");
	lv_label_set_long_mode(ui->screen_12_label_1, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->screen_12_label_1, 19, 19);
	lv_obj_set_size(ui->screen_12_label_1, 196, 200);

	//Write style for screen_12_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_12_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_12_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_12_label_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_12_label_1, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->screen_12_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->screen_12_label_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->screen_12_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_12_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_12_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_12_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_12_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_12_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_12_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_12_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_12_btn_1
	ui->screen_12_btn_1 = lv_btn_create(ui->screen_12);
	ui->screen_12_btn_1_label = lv_label_create(ui->screen_12_btn_1);
	lv_label_set_text(ui->screen_12_btn_1_label, "" LV_SYMBOL_LEFT " ");
	lv_label_set_long_mode(ui->screen_12_btn_1_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->screen_12_btn_1_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->screen_12_btn_1, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->screen_12_btn_1_label, LV_PCT(100));
	lv_obj_set_pos(ui->screen_12_btn_1, 10, 248);
	lv_obj_set_size(ui->screen_12_btn_1, 100, 50);

	//Write style for screen_12_btn_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_12_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_12_btn_1, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->screen_12_btn_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_12_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_12_btn_1, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_12_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_12_btn_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_12_btn_1, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->screen_12_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_12_btn_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_12_btn_2
	ui->screen_12_btn_2 = lv_btn_create(ui->screen_12);
	ui->screen_12_btn_2_label = lv_label_create(ui->screen_12_btn_2);
	lv_label_set_text(ui->screen_12_btn_2_label, "" LV_SYMBOL_RIGHT "");
	lv_label_set_long_mode(ui->screen_12_btn_2_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->screen_12_btn_2_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->screen_12_btn_2, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->screen_12_btn_2_label, LV_PCT(100));
	lv_obj_set_pos(ui->screen_12_btn_2, 123, 248);
	lv_obj_set_size(ui->screen_12_btn_2, 100, 50);

	//Write style for screen_12_btn_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->screen_12_btn_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_12_btn_2, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->screen_12_btn_2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->screen_12_btn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_12_btn_2, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_12_btn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_12_btn_2, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_12_btn_2, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->screen_12_btn_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_12_btn_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//The custom code of screen_12.
	

	//Update current screen layout.
	lv_obj_update_layout(ui->screen_12);

	//Init events for screen.
	events_init_screen_12(ui);
}
