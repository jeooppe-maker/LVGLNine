#include "../../GUI.h"



void GUI_initScreen__screen()
{
    GUI_Screen__screen = lv_obj_create(NULL);
    lv_obj_remove_flag(GUI_Screen__screen, LV_OBJ_FLAG_SCROLLABLE);
    GUI_Button__screen__button = lv_button_create(GUI_Screen__screen);
    lv_obj_set_align(GUI_Button__screen__button, LV_ALIGN_BOTTOM_LEFT);
    lv_obj_set_size(GUI_Button__screen__button, 100, 50);

    GUI_Label__screen__label = lv_label_create(GUI_Button__screen__button);
    lv_label_set_long_mode(GUI_Label__screen__label, LV_LABEL_LONG_WRAP);
    lv_obj_set_align(GUI_Label__screen__label, LV_ALIGN_CENTER);
    lv_obj_set_size(GUI_Label__screen__label, LV_SIZE_CONTENT, LV_SIZE_CONTENT);

    GUI_Button__screen__button_1 = lv_button_create(GUI_Screen__screen);
    lv_obj_set_align(GUI_Button__screen__button_1, LV_ALIGN_BOTTOM_LEFT);
    lv_obj_set_x(GUI_Button__screen__button_1, 161);
    lv_obj_set_size(GUI_Button__screen__button_1, 100, 50);

    GUI_Label__screen__label_1 = lv_label_create(GUI_Button__screen__button_1);
    lv_label_set_long_mode(GUI_Label__screen__label_1, LV_LABEL_LONG_WRAP);
    lv_obj_set_align(GUI_Label__screen__label_1, LV_ALIGN_CENTER);
    lv_obj_set_size(GUI_Label__screen__label_1, LV_SIZE_CONTENT, LV_SIZE_CONTENT);

    GUI_Arc__screen__arc = lv_arc_create(GUI_Screen__screen);
    lv_arc_set_value(GUI_Arc__screen__arc, 50);
    lv_arc_set_bg_angles(GUI_Arc__screen__arc, 120, 60);
    lv_obj_set_align(GUI_Arc__screen__arc, LV_ALIGN_CENTER);
    lv_obj_set_y(GUI_Arc__screen__arc, -41);
    lv_obj_set_size(GUI_Arc__screen__arc, 300, 300);
    lv_obj_add_event_cb(GUI_Arc__screen__arc, GUI_event__Arc__screen__arc__Value_Changed, LV_EVENT_VALUE_CHANGED, NULL);

    GUI_Label__screen__label_2 = lv_label_create(GUI_Arc__screen__arc);
    lv_label_set_long_mode(GUI_Label__screen__label_2, LV_LABEL_LONG_WRAP);
    lv_obj_set_align(GUI_Label__screen__label_2, LV_ALIGN_CENTER);
    lv_obj_set_size(GUI_Label__screen__label_2, 200, 40);


    GUI_initScreenStyles__screen();
    GUI_initScreenTexts__screen();
}


void GUI_initScreenTexts__screen()
{
    lv_label_set_text(GUI_Label__screen__label, "OK");
    lv_label_set_text(GUI_Label__screen__label_1, "Cancel");
    lv_label_set_text(GUI_Label__screen__label_2, "05555555555");
}


void GUI_initScreenStyles__screen()
{
    lv_obj_add_style(GUI_Button__screen__button_1, &GUI_Style__class_jiH38oh8eJZj3C__, LV_PART_MAIN | LV_STATE_DEFAULT);

    lv_obj_add_style(GUI_Label__screen__label_2, &GUI_Style__class_ny1LQtZTOS7BTE__, LV_PART_MAIN | LV_STATE_DEFAULT);

}


