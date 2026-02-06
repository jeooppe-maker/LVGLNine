#include "../../GUI.h"



void GUI_initGlobalStyles()
{
    lv_style_init(&GUI_Style__class_jiH38oh8eJZj3C__);
    lv_style_set_bg_color(&GUI_Style__class_jiH38oh8eJZj3C__, lv_color_make(255, 0, 0));
    lv_style_set_bg_opa(&GUI_Style__class_jiH38oh8eJZj3C__, 255);
    lv_style_set_radius(&GUI_Style__class_jiH38oh8eJZj3C__, 30);

    lv_style_init(&GUI_Style__class_ny1LQtZTOS7BTE__);
    lv_style_set_text_font(&GUI_Style__class_ny1LQtZTOS7BTE__, &font_2);
    lv_style_set_text_color(&GUI_Style__class_ny1LQtZTOS7BTE__, lv_color_make(0, 0, 0));
    lv_style_set_text_opa(&GUI_Style__class_ny1LQtZTOS7BTE__, 255);
    lv_style_set_text_letter_space(&GUI_Style__class_ny1LQtZTOS7BTE__, 5);
    lv_style_set_text_line_space(&GUI_Style__class_ny1LQtZTOS7BTE__, 5);
    lv_style_set_text_align(&GUI_Style__class_ny1LQtZTOS7BTE__, LV_TEXT_ALIGN_CENTER);

}


