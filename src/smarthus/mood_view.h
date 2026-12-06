#pragma once
#include <lvgl.h>
namespace smarthus {
inline void swipeHandle(lv_obj_t* root,int width){
 auto* o=lv_obj_create(root);lv_obj_remove_style_all(o);lv_obj_set_pos(o,(width-32)/2,10);lv_obj_set_size(o,32,3);lv_obj_set_style_radius(o,2,0);lv_obj_set_style_bg_color(o,lv_color_hex(0x333333),0);lv_obj_set_style_bg_opa(o,LV_OPA_COVER,0);lv_obj_remove_flag(o,LV_OBJ_FLAG_CLICKABLE);lv_obj_remove_flag(o,LV_OBJ_FLAG_SCROLLABLE);
}
class MoodView {
 lv_obj_t* root=nullptr,*tiles[4]{},*labels[4]{},*icons[4]{};
 using Send=void(*)(int);Send send=nullptr;
 int active=2;bool ready=true;
 struct Action{MoodView* self;int i;};Action actions[4]{};
 static constexpr unsigned colors[4]={0xefae79,0xf5d77c,0xe7a16c,0xa0aed7};
 static void click(lv_event_t* e){auto* a=static_cast<Action*>(lv_event_get_user_data(e));auto* v=a->self;if(!v->ready)return;if(v->send)v->send(a->i);else v->sync(a->i,true);}
 void paint(){if(!root)return;for(int i=0;i<4;i++){bool on=ready&&active==i;lv_obj_set_style_bg_color(tiles[i],lv_color_hex(on?0x252525:0x161616),0);lv_obj_set_style_border_color(tiles[i],lv_color_hex(on?colors[i]:0x414141),0);lv_obj_set_style_text_color(icons[i],lv_color_hex(on?colors[i]:0x666666),0);lv_obj_set_style_text_color(labels[i],lv_color_hex(on?0xdddddd:0x777777),0);}}
public:
 static constexpr const char* names[4]={"Morgen","Dag","Kveld","Natt"};
 void connect(Send cb){send=cb;ready=false;active=-1;}
 void sync(int i,bool enabled){if(i==active&&enabled==ready)return;active=i;ready=enabled;paint();}
 void unmount(){root=nullptr;send=nullptr;}
 void mount(lv_obj_t* p){root=p;lv_obj_set_style_bg_color(p,lv_color_hex(0x0b0b0b),0);lv_obj_remove_flag(p,LV_OBJ_FLAG_SCROLLABLE);swipeHandle(p,320);
 const char* glyphs[4]={"\xe2\x86\x91","\xe2\x98\x80","\xe2\x86\x93","\xe2\x98\xbe"};
 for(int i=0;i<4;i++){auto* o=tiles[i]=lv_obj_create(p);lv_obj_remove_style_all(o);lv_obj_set_pos(o,12,30+i*112);lv_obj_set_size(o,296,104);lv_obj_set_style_bg_opa(o,LV_OPA_COVER,0);lv_obj_set_style_radius(o,12,0);lv_obj_set_style_border_width(o,1,0);lv_obj_remove_flag(o,LV_OBJ_FLAG_SCROLLABLE);actions[i]={this,i};lv_obj_add_event_cb(o,click,LV_EVENT_CLICKED,&actions[i]);
 icons[i]=lv_label_create(o);lv_label_set_text(icons[i],glyphs[i]);lv_obj_set_style_text_font(icons[i],&lv_font_montserrat_40,0);lv_obj_align(icons[i],LV_ALIGN_TOP_MID,0,7);
 labels[i]=lv_label_create(o);lv_label_set_text(labels[i],names[i]);lv_obj_set_style_text_font(labels[i],&lv_font_montserrat_20,0);lv_obj_align(labels[i],LV_ALIGN_BOTTOM_MID,0,-12);
 }paint();}
};
}
