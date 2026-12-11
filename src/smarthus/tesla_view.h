#pragma once
#include <lvgl.h>
#include "mood_view.h"
#include "tesla_asset_generated.h"
namespace smarthus {
class TeslaView {
  lv_obj_t* root=nullptr;
  lv_obj_t* batteryLabel=nullptr,*batteryFill=nullptr;
  int battery=-1;
  lv_obj_t* launcher=nullptr,*controls=nullptr;
  static void navigate(lv_event_t* e){auto* v=static_cast<TeslaView*>(lv_event_get_user_data(e));bool open=lv_event_get_current_target(e)==v->launcher;if(open){lv_obj_add_flag(v->launcher,LV_OBJ_FLAG_HIDDEN);lv_obj_remove_flag(v->controls,LV_OBJ_FLAG_HIDDEN);}else{lv_obj_add_flag(v->controls,LV_OBJ_FLAG_HIDDEN);lv_obj_remove_flag(v->launcher,LV_OBJ_FLAG_HIDDEN);}}
  lv_obj_t* icons[4]{};
  lv_image_dsc_t masks[5]{};
  bool locked=true, heated=false, frunk=false, boot=false;
  using Send = void (*)(int);
  Send send=nullptr;
  bool ready[4]={true,true,true,true};
  lv_image_dsc_t logo{};
  lv_obj_t* tiles[4]{};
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
    m.header.cf=LV_COLOR_FORMAT_A8;m.header.w=96;m.header.h=72;m.header.stride=96;
    m.data_size=96*72;m.data=data;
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
    auto* o=box(x,y,w,h,0x10151b,23,1);tiles[key]=o;
    lv_obj_set_style_bg_grad_color(o,lv_color_hex(0x080b0e),0);
    lv_obj_set_style_bg_grad_dir(o,LV_GRAD_DIR_VER,0);
    lv_obj_set_style_border_color(o,lv_color_hex(0x8d969f),0);
    lv_obj_set_style_bg_color(o,lv_color_hex(0x303b46),LV_STATE_PRESSED);
    lv_obj_add_flag(o,LV_OBJ_FLAG_CLICKABLE);actions[key]={this,key};
    lv_obj_add_event_cb(o,event,LV_EVENT_CLICKED,&actions[key]);
  }
  void paint(){
    lv_image_set_src(icons[0],&masks[locked?0:1]);
    for(int i=0;i<4;i++){
      if(i==2)continue;
      unsigned color=!ready[i]?0x555555:((i==1&&heated)||(i==2&&frunk)||(i==3&&boot))?0x90d9ff:0xeeeeee;
      lv_obj_set_style_image_recolor(icons[i],lv_color_hex(color),0);
      lv_obj_set_style_border_color(tiles[i],lv_color_hex(!ready[i]?0x353b42:color==0x90d9ff?0x90d9ff:0x8d969f),0);
    }
  }
public:
  void connect(Send cb){send=cb;}
  bool syncBattery(int value){if(!root||battery==value)return false;battery=value;if(value<0)lv_label_set_text(batteryLabel,"--%");else lv_label_set_text_fmt(batteryLabel,"%d%%",value);lv_obj_center(batteryLabel);lv_obj_set_y(batteryLabel,35);lv_obj_set_width(batteryFill,value<0?0:76*value/100);return true;}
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
    auto* screenRoot=root;
    controls=box(0,24,480,296,0x000000);lv_obj_set_style_pad_all(controls,0,0);root=controls;
    initMask(0,lockClosed);initMask(1,lockOpen);initMask(2,heatIcon);
    initMask(3,hoodIcon);initMask(4,trunkIcon);
    hit(0,8,152,110,132);hit(3,126,152,110,132);hit(1,244,152,110,132);
    makeIcon(0,15,182);makeIcon(3,133,182);makeIcon(1,251,182);
    auto* b=box(362,152,110,132,0x10151b,23,1);
    batteryLabel=lv_label_create(b);lv_obj_set_style_text_font(batteryLabel,&lv_font_montserrat_28,0);lv_obj_set_style_text_color(batteryLabel,lv_color_hex(0xeeeeee),0);
    auto* track=lv_obj_create(b);lv_obj_remove_style_all(track);lv_obj_set_pos(track,16,86);lv_obj_set_size(track,76,7);lv_obj_set_style_bg_color(track,lv_color_hex(0x333333),0);lv_obj_set_style_bg_opa(track,LV_OPA_COVER,0);lv_obj_set_style_radius(track,3,0);lv_obj_remove_flag(track,LV_OBJ_FLAG_SCROLLABLE);
    batteryFill=lv_obj_create(track);lv_obj_remove_style_all(batteryFill);lv_obj_set_pos(batteryFill,0,0);lv_obj_set_height(batteryFill,7);lv_obj_set_style_bg_color(batteryFill,lv_color_hex(0x79b68a),0);lv_obj_set_style_bg_opa(batteryFill,LV_OPA_COVER,0);lv_obj_set_style_radius(batteryFill,3,0);
    battery=-2;syncBattery(send?-1:78);
    paint();
    auto* back=box(8,6,48,40,0x161616,10,1);lv_obj_add_flag(back,LV_OBJ_FLAG_CLICKABLE);
    auto* arrow=lv_label_create(back);lv_label_set_text(arrow,LV_SYMBOL_LEFT);lv_obj_set_style_text_color(arrow,lv_color_hex(0xeeeeee),0);lv_obj_center(arrow);lv_obj_add_event_cb(back,navigate,LV_EVENT_CLICKED,this);
    root=screenRoot;
    launcher=box(160,88,160,144,0x000000);lv_obj_add_flag(launcher,LV_OBJ_FLAG_CLICKABLE);
    logo.header.magic=LV_IMAGE_HEADER_MAGIC;logo.header.cf=LV_COLOR_FORMAT_A8;logo.header.w=64;logo.header.h=64;logo.header.stride=64;logo.data_size=sizeof(teslaLogo);logo.data=teslaLogo;
    auto* image=lv_image_create(launcher);lv_image_set_src(image,&logo);lv_obj_set_style_image_recolor(image,lv_color_hex(0xffffff),0);lv_obj_set_style_image_recolor_opa(image,LV_OPA_COVER,0);lv_obj_remove_flag(image,LV_OBJ_FLAG_CLICKABLE);lv_image_set_scale(image,512);lv_obj_center(image);
    lv_obj_add_event_cb(launcher,navigate,LV_EVENT_CLICKED,this);
    lv_obj_add_flag(controls,LV_OBJ_FLAG_HIDDEN);
    swipeHandle(root,480);
  }
  void unmount(){root=nullptr;launcher=nullptr;controls=nullptr;send=nullptr;}
};
}
