#pragma once
#include <lvgl.h>
#include "tesla_asset_generated.h"
namespace smarthus {
class TeslaView {
  lv_obj_t* root=nullptr;
  lv_obj_t* lockLabel=nullptr;
  lv_obj_t* lockIcon=nullptr;
  lv_obj_t* defrost=nullptr;
  lv_obj_t* front=nullptr;
  lv_obj_t* rear=nullptr;
  bool locked=true, heated=false, frunk=false, boot=false;
  using Send = void (*)(int);
  Send send=nullptr;
  bool ready[4]={true,true,true,true};
  lv_image_dsc_t car{};
  struct Action { TeslaView* self; int key; };
  Action actions[4]{};
  lv_point_precise_t points[32][2]{};
  int count=0;
  lv_obj_t* box(int x,int y,int w,int h,unsigned bg,int radius=0,int border=0){
    auto* o=lv_obj_create(root);lv_obj_remove_style_all(o);
    lv_obj_set_pos(o,x,y);lv_obj_set_size(o,w,h);
    lv_obj_set_style_bg_color(o,lv_color_hex(bg),0);
    lv_obj_set_style_bg_opa(o,LV_OPA_COVER,0);
    lv_obj_set_style_radius(o,radius,0);
    lv_obj_set_style_border_width(o,border,0);
    lv_obj_set_style_border_color(o,lv_color_hex(0xaaaaaa),0);
    lv_obj_remove_flag(o,LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(o,LV_OBJ_FLAG_CLICKABLE);
    return o;
  }
  void line(int x,int y,int xx,int yy){
    if(count>=32)return;
    auto& p=points[count++];p[0]={x,y};p[1]={xx,yy};
    auto* o=lv_line_create(root);lv_line_set_points(o,p,2);
    lv_obj_set_pos(o,0,0);lv_obj_set_style_line_width(o,2,0);
    lv_obj_set_style_line_color(o,lv_color_hex(0xeeeeee),0);
    lv_obj_set_style_line_rounded(o,true,0);
    lv_obj_remove_flag(o,LV_OBJ_FLAG_CLICKABLE);
  }
  lv_obj_t* label(const char* s,int x,int y){
    auto* o=lv_label_create(root);lv_label_set_text(o,s);
    lv_obj_set_style_text_font(o,&lv_font_montserrat_20,0);
    lv_obj_set_style_text_color(o,lv_color_hex(0xeeeeee),0);
    lv_obj_set_pos(o,x,y);return o;
  }
  static void event(lv_event_t* e){
    auto* a=static_cast<Action*>(lv_event_get_user_data(e));auto* v=a->self;
    if(!v->ready[a->key])return;
    if(v->send){v->send(a->key);return;}
    switch(a->key){case 0:v->locked=!v->locked;break;case 1:v->heated=!v->heated;break;case 2:v->frunk=true;break;case 3:v->boot=!v->boot;break;}
    v->paint();
  }
  void hit(int key,int x,int y,int w,int h){
    auto* o=box(x,y,w,h,0);lv_obj_set_style_bg_opa(o,LV_OPA_TRANSP,0);
    lv_obj_add_flag(o,LV_OBJ_FLAG_CLICKABLE);actions[key]={this,key};
    lv_obj_add_event_cb(o,event,LV_EVENT_CLICKED,&actions[key]);
  }
  void paint(){
    lv_label_set_text(lockLabel,!ready[0]?"--":locked?"Las opp":"Las");
    lv_obj_set_style_opa(lockIcon,ready[0]?LV_OPA_COVER:LV_OPA_40,0);
    lv_obj_set_x(lockIcon,locked?92:99);
    lv_obj_set_style_bg_color(defrost,lv_color_hex(!ready[1]?0x0b0b0b:heated?0x555555:0x161616),0);
    lv_obj_set_style_bg_color(front,lv_color_hex(frunk?0x777777:!ready[2]?0x0b0b0b:0x202020),0);
    lv_obj_set_style_bg_color(rear,lv_color_hex(!ready[3]?0x0b0b0b:boot?0x777777:0x202020),0);
  }
public:
  void connect(Send cb){send=cb;}
  bool sync(const bool* active,const bool* enabled){
    if(!root)return false;
    bool changed=locked!=active[0]||heated!=active[1]||frunk!=active[2]||boot!=active[3];
    for(int i=0;i<4;i++){changed|=ready[i]!=enabled[i];ready[i]=enabled[i];}
    locked=active[0];heated=active[1];frunk=active[2];boot=active[3];
    if(changed)paint();return changed;
  }
  void mount(lv_obj_t* screen){
    root=screen;count=0;for(auto& r:ready)r=!send;locked=true;heated=false;frunk=false;boot=false;
    lv_obj_set_style_bg_color(root,lv_color_hex(0x0b0b0b),0);
    lv_obj_set_style_bg_opa(root,LV_OPA_COVER,0);
    lv_obj_remove_flag(root,LV_OBJ_FLAG_SCROLLABLE);
    box(20,18,440,54,0x161616,16,1);
    defrost=box(241,20,217,50,0x161616,14);
    box(239,27,1,36,0x888888);
    lockIcon=box(92,29,14,17,0x161616,6,2);box(89,39,20,16,0xeeeeee,3);lockLabel=label("Las opp",119,35);
    // windshield and three rising heat strokes
    line(332,37,339,31);line(339,31,361,31);line(361,31,368,37);
    line(332,37,337,53);line(368,37,363,53);
    for(int x=342;x<=358;x+=8){line(x,54,x+3,49);line(x+3,49,x-1,43);line(x-1,43,x+2,38);}
    box(20,88,440,1,0x777777);
    car.header.magic=LV_IMAGE_HEADER_MAGIC;car.header.cf=LV_COLOR_FORMAT_RGB565;
    car.header.w=424;car.header.h=174;car.header.stride=848;
    car.data_size=sizeof(teslaPixels);car.data=teslaPixels;
    auto* image=lv_image_create(root);lv_image_set_src(image,&car);lv_obj_set_pos(image,28,132);
    lv_obj_remove_flag(image,LV_OBJ_FLAG_CLICKABLE);
    for(int y=145;y<199;y+=8)box(77,y,1,4,0xaaaaaa);
    for(int y=145;y<181;y+=8)box(385,y,1,4,0xaaaaaa);
    front=box(66,118,24,24,0x202020,12,1);
    rear=box(374,118,24,24,0x202020,12,1);
    hit(0,20,18,220,54);hit(1,240,18,220,54);
    hit(2,54,106,48,48);hit(3,362,106,48,48);
    paint();
  }
  void unmount(){root=nullptr;send=nullptr;}
};
}
