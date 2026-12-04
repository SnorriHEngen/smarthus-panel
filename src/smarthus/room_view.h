#pragma once
#include "room_model.h"
#include <lvgl.h>
namespace smarthus {
class RoomView {
 struct Binding { RoomView* view; std::size_t index; lv_obj_t* button; lv_obj_t* label; lv_obj_t* slider; };
 RoomModel& model;
 Binding bindings[3]{};
 static void toggle(lv_event_t* e) {
   auto* b = static_cast<Binding*>(lv_event_get_user_data(e));
   b->view->model.toggle(b->index); b->view->refresh();
 }
 static void dim(lv_event_t* e) {
   auto* b = static_cast<Binding*>(lv_event_get_user_data(e));
   b->view->model.dim(b->index, lv_slider_get_value(b->slider)); b->view->refresh();
 }
public:
 explicit RoomView(RoomModel& m): model(m) {}
 void mount(lv_obj_t* screen) {
   lv_obj_set_style_bg_color(screen, lv_color_hex(0x151922), 0);
   auto* title = lv_label_create(screen);
   lv_label_set_text(title, "Kontor");
   lv_obj_set_style_text_color(title, lv_color_white(), 0);
   lv_obj_align(title, LV_ALIGN_TOP_LEFT, 16, 16);
   for(std::size_t i=0;i<3;++i) {
     auto& b=bindings[i]; b.view=this; b.index=i;
     b.button=lv_button_create(screen);
     lv_obj_set_size(b.button, 140, 84);
     lv_obj_set_pos(b.button, 16+154*i, 66);
     b.label=lv_label_create(b.button); lv_obj_center(b.label);
     lv_obj_add_event_cb(b.button,toggle,LV_EVENT_CLICKED,&b);
     b.slider=lv_slider_create(screen);
     lv_obj_set_size(b.slider, 120, 16);
     lv_obj_set_pos(b.slider,26+154*i,180);
     lv_slider_set_range(b.slider,0,100);
     lv_obj_add_event_cb(b.slider,dim,LV_EVENT_VALUE_CHANGED,&b);
   }
   refresh();
 }
 void refresh() {
   for(auto& b:bindings) {
     auto state=model.light(b.index);
     lv_label_set_text_fmt(b.label,"%s\n%s",state.name,state.on?"On":"Off");
     lv_obj_set_style_bg_color(b.button,lv_color_hex(state.on?0x287ac0:0x414854),0);
     lv_slider_set_value(b.slider,state.brightness,LV_ANIM_OFF);
   }
 }
};
}
