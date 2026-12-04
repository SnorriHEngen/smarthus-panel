#pragma once
#include <lvgl.h>
#include <cstdio>
namespace smarthus {
class LivingView {
  lv_obj_t* root=nullptr;
  int page=0, source=0, levels[3]={65,85,35}, last[3]={65,85,35};
  int temp[2]={44,46}; bool enabled[2]={true,true}; int fan=0;
  lv_obj_t* values[3]{};
  lv_obj_t* dialValue=nullptr;
  struct Action { LivingView* self; int code; };
  Action actions[32]{}; int count=0;
  static constexpr const char* names[3]={"Kjøkkenøy","Kjøkken","Stue"};
  static constexpr const char* fans[5]={"Auto","Quiet","Low","Medium","High"};
  static void event(lv_event_t* e) {
    auto* a=static_cast<Action*>(lv_event_get_user_data(e)); a->self->act(a->code,e);
  }
  void bind(lv_obj_t* o,int code,lv_event_code_t type=LV_EVENT_CLICKED) {
    auto& a=actions[count++]; a={this,code}; lv_obj_add_event_cb(o,event,type,&a);
  }
  lv_obj_t* panel(int x,int y,int w,int h,unsigned color=0x242826) {
    auto* o=lv_obj_create(root); lv_obj_remove_style_all(o);
    lv_obj_set_pos(o,x,y); lv_obj_set_size(o,w,h);
    lv_obj_set_style_bg_color(o,lv_color_hex(color),0); lv_obj_set_style_bg_opa(o,LV_OPA_COVER,0);
    lv_obj_set_style_radius(o,10,0); lv_obj_remove_flag(o,LV_OBJ_FLAG_SCROLLABLE); return o;
  }
  lv_obj_t* label(lv_obj_t* parent,const char* s,int x,int y,unsigned color=0xf2eee6,const lv_font_t* font=&lv_font_montserrat_14) {
    auto* o=lv_label_create(parent); lv_label_set_text(o,s); lv_obj_set_style_text_color(o,lv_color_hex(color),0);
    lv_obj_set_style_text_font(o,font,0); lv_obj_set_pos(o,x,y); return o;
  }
  void button(const char* s,int x,int y,int w,int h,int code,bool active=false) {
    auto* o=panel(x,y,w,h,active?0x54432d:0x242826); auto* l=label(o,s,0,0,active?0xedc48c:0xf2eee6); lv_obj_center(l); bind(o,code);
  }
  void toggle(int i) { if(levels[i]) {last[i]=levels[i];levels[i]=0;} else levels[i]=last[i]?last[i]:75; }
  void act(int c,lv_event_t* e) {
    if(c>=20&&c<23) {
      int i=c-20; levels[i]=lv_slider_get_value(static_cast<lv_obj_t*>(lv_event_get_target(e)));
      if(levels[i])last[i]=levels[i]; lv_label_set_text_fmt(values[i],"%d%%",levels[i]); return;
    }
    if(c==30) {temp[source]=lv_arc_get_value(static_cast<lv_obj_t*>(lv_event_get_target(e))); updateTemp();return;}
    if(c<3)page=c;
    else if(c>=10&&c<13)toggle(c-10);
    else if(c==13){bool any=levels[0]||levels[1]||levels[2];for(int i=0;i<3;i++)if(any){if(levels[i])last[i]=levels[i];levels[i]=0;}else levels[i]=last[i]?last[i]:75;}
    else if(c==14||c==15){int morning[3]={80,100,80},evening[3]={30,20,40};for(int i=0;i<3;i++)levels[i]=last[i]=(c==14?morning:evening)[i];}
    else if(c==16){for(int i=0;i<3;i++){if(levels[i])last[i]=levels[i];levels[i]=0;}}
    else if(c==40||c==41)source=c-40;
    else if(c==42&&temp[source]>32)--temp[source];
    else if(c==43&&temp[source]<60)++temp[source];
    else if(c==44)enabled[source]=!enabled[source];
    else if(c==45)fan=(fan+1)%5;
    // Rebuild after the input event has returned.
    lv_async_call([](void* p){static_cast<LivingView*>(p)->render();},this);
  }
  void updateTemp(){lv_label_set_text_fmt(dialValue,"%d,%d°",temp[source]/2,(temp[source]%2)*5);}
  void render(){
    lv_obj_clean(root);count=0;
    label(root,"STUE & KJØKKEN",12,12,0xa6aaa9);
    if(page==0){
      label(root,"22,1°",110,55,0xf2eee6,&lv_font_montserrat_20);
      label(root,"Innetemperatur",103,83,0xa6aaa9);
      button("Belysning",12,120,296,65,1);
      char s[64];std::snprintf(s,sizeof(s),"Gulv %d,%d°  |  Pumpe %d,%d°",temp[0]/2,temp[0]%2*5,temp[1]/2,temp[1]%2*5);
      button(s,12,195,296,65,2);
      label(root,"STEMNING",12,278,0xa6aaa9);
      button("Morgen",12,302,144,50,14);button("Kveld",164,302,144,50,15);button("Alt av",12,362,296,48,16);
    }else if(page==1){
      label(root,"Belysning",12,40,0xf2eee6,&lv_font_montserrat_20);
      button("Alle",248,34,60,36,13);
      for(int i=0;i<3;i++){
        int x=12+i*100; button(names[i],x,82,96,38,10+i);
        auto* slider=lv_slider_create(root);lv_obj_set_pos(slider,x+12,134);lv_obj_set_size(slider,72,196);
        lv_slider_set_range(slider,0,100);lv_slider_set_value(slider,levels[i],LV_ANIM_OFF);
        lv_obj_set_style_bg_color(slider,lv_color_hex(0x242826),LV_PART_MAIN);
        lv_obj_set_style_bg_color(slider,lv_color_hex(0xc8a16c),LV_PART_INDICATOR);
        lv_obj_set_style_bg_opa(slider,LV_OPA_TRANSP,LV_PART_KNOB);
        lv_obj_set_style_radius(slider,10,LV_PART_MAIN);lv_obj_set_style_radius(slider,10,LV_PART_INDICATOR);
        values[i]=label(root,"",x+23,340,0xedc48c,&lv_font_montserrat_20);
        lv_label_set_text_fmt(values[i],"%d%%",levels[i]);bind(slider,20+i,LV_EVENT_VALUE_CHANGED);
      }
      button("Morgen",12,376,96,38,14);button("Kveld",112,376,96,38,15);button("Alt av",212,376,96,38,16);
    }else{
      label(root,"Varme",12,40,0xf2eee6,&lv_font_montserrat_20);
      button("Gulvvarme",12,76,144,48,40,source==0);button("Varmepumpe",164,76,144,48,41,source==1);
      auto* arc=lv_arc_create(root);lv_obj_set_pos(arc,53,130);lv_obj_set_size(arc,214,214);
      lv_arc_set_range(arc,32,60);lv_arc_set_value(arc,temp[source]);
      lv_obj_set_style_arc_color(arc,lv_color_hex(0x454a45),LV_PART_MAIN);
      lv_obj_set_style_arc_color(arc,lv_color_hex(0xe4ad73),LV_PART_INDICATOR);
      lv_obj_set_style_bg_color(arc,lv_color_hex(0xedc48c),LV_PART_KNOB);
      bind(arc,30,LV_EVENT_VALUE_CHANGED);
      auto* l=label(root,"ØNSKET",0,0,0xa6aaa9);lv_obj_align(l,LV_ALIGN_TOP_MID,0,195);
      dialValue=label(root,"",0,0,0xf2eee6,&lv_font_montserrat_20);updateTemp();lv_obj_align(dialValue,LV_ALIGN_TOP_MID,0,225);
      button("-",12,345,64,48,42);button(enabled[source]?"På":"Av",112,345,96,48,44,enabled[source]);button("+",244,345,64,48,43);
      if(source==1)button(fans[fan],100,399,120,32,45);
    }
    button("Hjem",12,438,96,36,0,page==0);button("Lys",112,438,96,36,1,page==1);button("Varme",212,438,96,36,2,page==2);
  }
public:
  void mount(lv_obj_t* screen){root=screen;lv_obj_set_style_bg_color(root,lv_color_hex(0x141719),0);lv_obj_remove_flag(root,LV_OBJ_FLAG_SCROLLABLE);render();}
};
}
