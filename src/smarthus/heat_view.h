#pragma once
#include <lvgl.h>
#include "mood_view.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>
namespace smarthus {
struct HeatState {
  float current=21.5f,target=23.5f,low=16,high=30,step=.5f;
  bool ready=true,on=true,heating=true,power=true;
  int fan=2,fanCount=5;
};
class HeatView {
  lv_obj_t *root=nullptr,*wheel=nullptr,*digits[5]{},*room=nullptr,*power=nullptr,*fan=nullptr,*dot=nullptr,*band=nullptr,*marks[2]{},*bars[8]{};
  lv_point_precise_t points[16][2]{};
  int np=0,startY=0;
  float start=0;
  bool dragging=false;
  HeatState s;
  using Send=void(*)(int,float);
  Send send=nullptr;
  lv_obj_t* rect(lv_obj_t* p,int x,int y,int w,int h,unsigned c,int r=0){
    auto* o=lv_obj_create(p);lv_obj_remove_style_all(o);lv_obj_set_pos(o,x,y);lv_obj_set_size(o,w,h);
    lv_obj_set_style_bg_color(o,lv_color_hex(c),0);lv_obj_set_style_bg_opa(o,LV_OPA_COVER,0);lv_obj_set_style_radius(o,r,0);
    lv_obj_remove_flag(o,LV_OBJ_FLAG_SCROLLABLE);lv_obj_remove_flag(o,LV_OBJ_FLAG_CLICKABLE);return o;
  }
  lv_obj_t* label(lv_obj_t* p,int x,int y,int w,const lv_font_t* f){
    auto* o=lv_label_create(p);lv_obj_set_pos(o,x,y);lv_obj_set_width(o,w);lv_obj_set_style_text_align(o,LV_TEXT_ALIGN_CENTER,0);lv_obj_set_style_text_font(o,f,0);return o;
  }
  void color(lv_obj_t* o,unsigned c){lv_obj_set_style_bg_color(o,lv_color_hex(c),0);}
  void txt(lv_obj_t* o,float v,bool degree,unsigned c){
    char b[24];if(std::isfinite(v)){snprintf(b,sizeof(b),"%.1f%s",v,degree?"°":"");for(char* p=b;*p;p++)if(*p=='.')*p=',';}else snprintf(b,sizeof(b),"--");
    lv_label_set_text(o,b);lv_obj_set_style_text_color(o,lv_color_hex(c),0);
  }
  void paint(){
    if(!root)return;
    unsigned accent=s.ready&&s.on?0xffb675:0x666666;
    txt(room,s.current,true,0xdddddd);
    for(int i=0;i<5;i++){float v=s.target+(2-i)*s.step;txt(digits[i],v>=s.low-.001f&&v<=s.high+.001f?v:NAN,i==2,i==2?accent:(i==1||i==3?0x626262:0x303030));}
    color(band,s.on&&s.ready?0x302720:0x181818);for(auto* m:marks)color(m,accent);
    color(dot,s.ready&&s.heating?0xffb675:0x444444);
    lv_obj_set_style_text_color(power,lv_color_hex(accent),0);
    lv_obj_set_style_text_color(fan,lv_color_hex(s.ready&&s.on&&s.fanCount?0xcccccc:0x555555),0);
    for(int i=0;i<8;i++){if(i<s.fanCount){lv_obj_remove_flag(bars[i],LV_OBJ_FLAG_HIDDEN);color(bars[i],s.ready&&s.on&&i<=s.fan?0xffb675:0x333333);}else lv_obj_add_flag(bars[i],LV_OBJ_FLAG_HIDDEN);}
  }
  static void event(lv_event_t* e){
    auto* v=static_cast<HeatView*>(lv_event_get_user_data(e));auto code=lv_event_get_code(e);auto* obj=static_cast<lv_obj_t*>(lv_event_get_current_target(e));
    if(obj==v->wheel){
      auto* in=lv_indev_active();lv_point_t p{};if(in)lv_indev_get_point(in,&p);
      if(code==LV_EVENT_PRESSED&&in&&v->s.ready&&v->s.on&&std::isfinite(v->s.target)){v->dragging=true;v->startY=p.y;v->start=v->s.target;}
      else if(code==LV_EVENT_PRESSING&&v->dragging&&in){float n=v->start+roundf((p.y-v->startY)/42.f)*v->s.step;v->s.target=fmaxf(v->s.low,fminf(v->s.high,n));v->paint();}
      else if((code==LV_EVENT_RELEASED||code==LV_EVENT_PRESS_LOST)&&v->dragging){v->dragging=false;if(v->send&&v->start!=v->s.target)v->send(0,v->s.target);}
    }else if(code==LV_EVENT_CLICKED&&v->s.ready){
      if(obj==lv_obj_get_parent(v->power)&&v->s.power){v->s.on=!v->s.on;if(v->send)v->send(1,v->s.on);else v->s.heating=v->s.on;}
      else if(obj==lv_obj_get_parent(v->fan)&&v->s.on&&v->s.fanCount){v->s.fan=(v->s.fan+1)%v->s.fanCount;if(v->send)v->send(2,v->s.fan);}
      v->paint();
    }
  }
  lv_obj_t* button(int x){auto* o=rect(root,x,400,142,68,0x151515,12);lv_obj_set_style_border_width(o,1,0);lv_obj_set_style_border_color(o,lv_color_hex(0x383838),0);lv_obj_add_flag(o,LV_OBJ_FLAG_CLICKABLE);lv_obj_add_event_cb(o,event,LV_EVENT_CLICKED,this);return o;}
public:
  void connect(Send cb){send=cb;s.ready=false;s.current=s.target=NAN;s.on=s.heating=false;s.fanCount=0;}
  void sync(const HeatState& state){if(!dragging){s=state;paint();}}
  void unmount(){root=nullptr;send=nullptr;dragging=false;}
  void mount(lv_obj_t* p){
    root=p;lv_obj_set_style_bg_color(root,lv_color_hex(0x0b0b0b),0);lv_obj_remove_flag(root,LV_OBJ_FLAG_SCROLLABLE);
    swipeHandle(root,320);
    room=label(root,0,29,320,&lv_font_montserrat_40);
    wheel=rect(root,12,100,296,272,0x101010,10);lv_obj_add_flag(wheel,LV_OBJ_FLAG_CLICKABLE);lv_obj_add_flag(wheel,LV_OBJ_FLAG_PRESS_LOCK);
    band=rect(wheel,0,100,296,72,0x302720);rect(wheel,0,100,296,1,0x68503b);rect(wheel,0,171,296,1,0x68503b);
    marks[0]=rect(wheel,0,135,10,3,0xffb675);marks[1]=rect(wheel,286,135,10,3,0xffb675);
    const int y[5]={10,53,105,180,231};
    for(int i=0;i<5;i++)digits[i]=label(wheel,0,y[i],296,i==2?&lv_font_montserrat_48:(i==1||i==3?&lv_font_montserrat_40:&lv_font_montserrat_28));
    for(auto e:{LV_EVENT_PRESSED,LV_EVENT_PRESSING,LV_EVENT_RELEASED,LV_EVENT_PRESS_LOST})lv_obj_add_event_cb(wheel,event,e,this);
    dot=rect(root,157,384,6,6,0x444444,3);
    auto* a=button(12);power=label(a,0,17,142,&lv_font_montserrat_40);lv_label_set_text(power,LV_SYMBOL_POWER);
    auto* b=button(166);fan=label(b,0,4,142,&lv_font_montserrat_28);lv_label_set_text(fan,"");
    // Four rounded fan blades around a central hub.
    for(int i=0;i<4;i++){auto* blade=rect(b,0,0,8,15,0xcccccc,4);lv_obj_set_pos(blade,i==0?67:i==1?77:i==2?67:57,i==0?5:i==1?18:i==2?27:18);if(i==1||i==3)lv_obj_set_size(blade,15,8);}
    rect(b,67,19,8,8,0xcccccc,4);
    for(int i=0;i<8;i++)bars[i]=rect(b,37+i*9,55-i*2,5,5+i*2,0x333333,1);
    paint();
  }
};
}
