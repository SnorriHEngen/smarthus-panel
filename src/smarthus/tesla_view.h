#pragma once
#include <lvgl.h>
#include "tesla_asset_generated.h"
namespace smarthus {
class TeslaView {
  lv_obj_t* root=nullptr;
  lv_obj_t* icons[4]{};
  lv_image_dsc_t masks[5]{};
  bool locked=true, heated=false, frunk=false, boot=false;
  using Send = void (*)(int);
  Send send=nullptr;
  bool ready[4]={true,true,true,true};
  lv_image_dsc_t car{};
  struct Action { TeslaView* self; int key; };
  Action actions[4]{};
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
  void initMask(int i,const uint8_t* data){
    auto& m=masks[i];m.header.magic=LV_IMAGE_HEADER_MAGIC;
    m.header.cf=LV_COLOR_FORMAT_A8;m.header.w=64;m.header.h=48;m.header.stride=64;
    m.data_size=64*48;m.data=data;
  }
  void makeIcon(int i,int x,int y){
    icons[i]=lv_image_create(root);
    lv_image_set_src(icons[i],&masks[i==0?0:i+1]);
    lv_obj_set_pos(icons[i],x,y);
    lv_obj_remove_flag(icons[i],LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_image_recolor_opa(icons[i],LV_OPA_COVER,0);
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
    lv_image_set_src(icons[0],&masks[locked?0:1]);
    for(int i=0;i<4;i++){
      unsigned color=!ready[i]?0x555555:((i==1&&heated)||(i==2&&frunk)||(i==3&&boot))?0x90d9ff:0xeeeeee;
      lv_obj_set_style_image_recolor(icons[i],lv_color_hex(color),0);
    }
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
    root=screen;for(auto& r:ready)r=!send;locked=true;heated=false;frunk=false;boot=false;
    lv_obj_set_style_bg_color(root,lv_color_hex(0x000000),0);
    lv_obj_set_style_bg_opa(root,LV_OPA_COVER,0);
    lv_obj_remove_flag(root,LV_OBJ_FLAG_SCROLLABLE);
    initMask(0,lockClosed);initMask(1,lockOpen);initMask(2,heatIcon);
    initMask(3,hoodIcon);initMask(4,trunkIcon);
    car.header.magic=LV_IMAGE_HEADER_MAGIC;car.header.cf=LV_COLOR_FORMAT_RGB565;
    car.header.w=424;car.header.h=174;car.header.stride=848;
    car.data_size=sizeof(teslaPixels);car.data=teslaPixels;
    auto* image=lv_image_create(root);lv_image_set_src(image,&car);lv_obj_set_pos(image,28,132);
    lv_obj_remove_flag(image,LV_OBJ_FLAG_CLICKABLE);
    makeIcon(0,103,18);makeIcon(1,308,18);
    makeIcon(2,45,103);makeIcon(3,354,103);
    for(int y=155;y<205;y+=8)box(77,y,1,4,0xaaaaaa);
    for(int y=155;y<184;y+=8)box(386,y,1,4,0xaaaaaa);
    hit(0,20,12,220,65);hit(1,240,12,220,65);
    hit(2,45,100,65,57);hit(3,350,100,70,57);
    paint();
  }
  void unmount(){root=nullptr;send=nullptr;}
};
}
