#pragma once
#include <lvgl.h>
#include "tesla_asset_generated.h"
namespace smarthus {
class TeslaView {
  lv_obj_t* root=nullptr;
  lv_obj_t* strokes[4][32]{};
  int strokeCount[4]{};
  int group=0;
  lv_obj_t* shackleEnd=nullptr;
  bool locked=true, heated=false, frunk=false, boot=false;
  using Send = void (*)(int);
  Send send=nullptr;
  bool ready[4]={true,true,true,true};
  lv_image_dsc_t car{};
  struct Action { TeslaView* self; int key; };
  Action actions[4]{};
  lv_point_precise_t points[96][2]{};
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
    if(count>=96)return;
    auto& p=points[count++];p[0]={x,y};p[1]={xx,yy};
    auto* o=lv_line_create(root);lv_line_set_points(o,p,2);
    lv_obj_set_pos(o,0,0);lv_obj_set_style_line_width(o,2,0);
    strokes[group][strokeCount[group]++]=o;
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
    for(int i=0;i<4;i++){
      unsigned color=!ready[i]?0x555555:((i==1&&heated)||(i==2&&frunk)||(i==3&&boot))?0x90d9ff:0xeeeeee;
      for(int j=0;j<strokeCount[i];j++)lv_obj_set_style_line_color(strokes[i][j],lv_color_hex(color),0);
    }
    if(locked)lv_obj_clear_flag(shackleEnd,LV_OBJ_FLAG_HIDDEN);
    else lv_obj_add_flag(shackleEnd,LV_OBJ_FLAG_HIDDEN);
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
    root=screen;count=0;for(auto& n:strokeCount)n=0;for(auto& r:ready)r=!send;locked=true;heated=false;frunk=false;boot=false;
    lv_obj_set_style_bg_color(root,lv_color_hex(0x000000),0);
    lv_obj_set_style_bg_opa(root,LV_OPA_COVER,0);
    lv_obj_remove_flag(root,LV_OBJ_FLAG_SCROLLABLE);
    group=0;
    line(124,40,146,40);line(146,40,146,59);line(146,59,124,59);line(124,59,124,40);
    line(129,40,129,30);line(129,30,133,25);line(133,25,140,25);line(140,25,145,30);
    line(145,30,145,40);shackleEnd=strokes[0][strokeCount[0]-1];
    group=1;
    line(320,35,329,27);line(329,27,351,27);line(351,27,360,35);
    line(320,35,326,56);line(360,35,354,56);
    for(int x=331;x<=347;x+=8){line(x,56,x+4,49);line(x+4,49,x-2,41);line(x-2,41,x+2,35);}
    car.header.magic=LV_IMAGE_HEADER_MAGIC;car.header.cf=LV_COLOR_FORMAT_RGB565;
    car.header.w=424;car.header.h=174;car.header.stride=848;
    car.data_size=sizeof(teslaPixels);car.data=teslaPixels;
    auto* image=lv_image_create(root);lv_image_set_src(image,&car);lv_obj_set_pos(image,28,132);
    lv_obj_remove_flag(image,LV_OBJ_FLAG_CLICKABLE);
    group=2;
    line(57,112,69,116);line(69,116,81,126);line(81,126,97,122);
    line(81,126,62,130);line(62,130,56,136);line(56,136,56,143);line(56,143,65,143);
    line(81,143,99,143);
    for(int j=0;j<8;j++){const int dx[]={8,6,0,-6,-8,-6,0,6,8};const int dy[]={0,6,8,6,0,-6,-8,-6,0};line(73+dx[j],143+dy[j],73+dx[j+1],143+dy[j+1]);}
    group=3;
    line(365,124,382,124);line(382,124,400,134);line(400,134,402,143);line(402,143,394,143);
    line(382,124,399,109);line(399,109,407,112);line(365,143,378,143);
    for(int j=0;j<8;j++){const int dx[]={8,6,0,-6,-8,-6,0,6,8};const int dy[]={0,6,8,6,0,-6,-8,-6,0};line(386+dx[j],143+dy[j],386+dx[j+1],143+dy[j+1]);}
    for(int y=155;y<205;y+=8)box(77,y,1,4,0xaaaaaa);
    for(int y=155;y<184;y+=8)box(386,y,1,4,0xaaaaaa);
    hit(0,20,12,220,65);hit(1,240,12,220,65);
    hit(2,45,100,65,57);hit(3,350,100,70,57);
    paint();
  }
  void unmount(){root=nullptr;send=nullptr;}
};
}
