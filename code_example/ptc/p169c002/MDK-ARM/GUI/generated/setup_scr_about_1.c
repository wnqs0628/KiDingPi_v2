/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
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



void setup_scr_about_1(lv_ui *ui)
{
    //Write codes about_1
    ui->about_1 = lv_obj_create(NULL);
    lv_obj_set_size(ui->about_1, 240, 280);
    lv_obj_set_scrollbar_mode(ui->about_1, LV_SCROLLBAR_MODE_OFF);

    //Write style for about_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->about_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->about_1, lv_color_hex(0xc5c5c5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->about_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes about_1_btn_1
    ui->about_1_btn_1 = lv_btn_create(ui->about_1);
    ui->about_1_btn_1_label = lv_label_create(ui->about_1_btn_1);
    lv_label_set_text(ui->about_1_btn_1_label, "BACK<<");
    lv_label_set_long_mode(ui->about_1_btn_1_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->about_1_btn_1_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->about_1_btn_1, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->about_1_btn_1_label, LV_PCT(100));
    lv_obj_set_pos(ui->about_1_btn_1, 14, 16);
    lv_obj_set_size(ui->about_1_btn_1, 88, 38);

    //Write style for about_1_btn_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->about_1_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->about_1_btn_1, lv_color_hex(0x474747), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->about_1_btn_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->about_1_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->about_1_btn_1, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->about_1_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->about_1_btn_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->about_1_btn_1, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->about_1_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->about_1_btn_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes about_1_img_1
    ui->about_1_img_1 = lv_img_create(ui->about_1);
    lv_obj_add_flag(ui->about_1_img_1, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->about_1_img_1, &_brice_alpha_122x52);
    lv_img_set_pivot(ui->about_1_img_1, 50,50);
    lv_img_set_angle(ui->about_1_img_1, 0);
    lv_obj_set_pos(ui->about_1_img_1, 112, 4);
    lv_obj_set_size(ui->about_1_img_1, 122, 52);

    //Write style for about_1_img_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->about_1_img_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->about_1_img_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->about_1_img_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->about_1_img_1, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes about_1_label_1
    ui->about_1_label_1 = lv_label_create(ui->about_1);
    lv_label_set_text(ui->about_1_label_1, "About Brial Inc");
    lv_label_set_long_mode(ui->about_1_label_1, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->about_1_label_1, 50, 68);
    lv_obj_set_size(ui->about_1_label_1, 144, 17);

    //Write style for about_1_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->about_1_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->about_1_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->about_1_label_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->about_1_label_1, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->about_1_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->about_1_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->about_1_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->about_1_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->about_1_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->about_1_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->about_1_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->about_1_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->about_1_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->about_1_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes about_1_label_2
    ui->about_1_label_2 = lv_label_create(ui->about_1);
    lv_label_set_text(ui->about_1_label_2, "     Brial inc(2022/9- ),first created by brial@Dr.Ulysses,then qssffp,lithium,wnqs0628,nuclear_cat etc. soon joined.It was first supposed a fake company,to create mods based on NTM/HBM.\n     In 2025/6,nuclear_cat left because of Dr.Ulysses' personality.As his(?) saying,Dr.Ulysses was too strict with others.\n    \n       ");
    lv_label_set_long_mode(ui->about_1_label_2, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->about_1_label_2, 11, 94);
    lv_obj_set_size(ui->about_1_label_2, 221, 131);

    //Write style for about_1_label_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->about_1_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->about_1_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->about_1_label_2, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->about_1_label_2, &lv_font_SourceHanSerifSC_Regular_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->about_1_label_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->about_1_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->about_1_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->about_1_label_2, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->about_1_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->about_1_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->about_1_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->about_1_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->about_1_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->about_1_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes about_1_btn_2
    ui->about_1_btn_2 = lv_btn_create(ui->about_1);
    ui->about_1_btn_2_label = lv_label_create(ui->about_1_btn_2);
    lv_label_set_text(ui->about_1_btn_2_label, "Next");
    lv_label_set_long_mode(ui->about_1_btn_2_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->about_1_btn_2_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->about_1_btn_2, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->about_1_btn_2_label, LV_PCT(100));
    lv_obj_set_pos(ui->about_1_btn_2, 184, 234);
    lv_obj_set_size(ui->about_1_btn_2, 48, 26);

    //Write style for about_1_btn_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->about_1_btn_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->about_1_btn_2, lv_color_hex(0x474747), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->about_1_btn_2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->about_1_btn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->about_1_btn_2, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->about_1_btn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->about_1_btn_2, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->about_1_btn_2, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->about_1_btn_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->about_1_btn_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of about_1.


    //Update current screen layout.
    lv_obj_update_layout(ui->about_1);

    //Init events for screen.
    events_init_about_1(ui);
}
