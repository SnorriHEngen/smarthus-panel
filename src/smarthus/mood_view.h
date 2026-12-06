#pragma once
#include <lvgl.h>
namespace smarthus {
inline void swipeHandle(lv_obj_t* root,int width){
 auto* o=lv_obj_create(root);lv_obj_remove_style_all(o);lv_obj_set_pos(o,(width-32)/2,10);lv_obj_set_size(o,32,3);lv_obj_set_style_radius(o,2,0);lv_obj_set_style_bg_color(o,lv_color_hex(0x333333),0);lv_obj_set_style_bg_opa(o,LV_OPA_COVER,0);lv_obj_remove_flag(o,LV_OBJ_FLAG_CLICKABLE);lv_obj_remove_flag(o,LV_OBJ_FLAG_SCROLLABLE);
}
class MoodView {
 lv_obj_t* root=nullptr,*tiles[4]{},*labels[4]{},*icons[4]{};
 using Send=void(*)(int);Send send=nullptr;
 lv_obj_t* strokes[4][16]{};int counts[4]{};
 lv_point_precise_t pts[4][16][2]{};
 void line(int i,int x,int y,int X,int Y){int n=counts[i]++;auto& p=pts[i][n];p[0]={x,y};p[1]={X,Y};auto* o=strokes[i][n]=lv_line_create(icons[i]);lv_line_set_points(o,p,2);lv_obj_set_pos(o,0,0);lv_obj_set_style_line_width(o,3,0);lv_obj_set_style_line_rounded(o,true,0);lv_obj_remove_flag(o,LV_OBJ_FLAG_CLICKABLE);}
 void icon(int i){counts[i]=0;
 if(i==3){line(i,35,4,23,6);line(i,23,6,15,15);line(i,15,15,14,27);line(i,14,27,21,37);line(i,21,37,33,40);line(i,33,40,45,34);line(i,45,34,34,30);line(i,34,30,28,21);line(i,28,21,29,11);line(i,29,11,35,4);return;}
 int y=i==1?22:30;
 line(i,20,y,23,y-8);line(i,23,y-8,30,y-12);line(i,30,y-12,37,y-8);line(i,37,y-8,40,y);
 if(i==1){line(i,40,y,37,y+8);line(i,37,y+8,30,y+12);line(i,30,y+12,23,y+8);line(i,23,y+8,20,y);line(i,30,3,30,7);line(i,30,37,30,41);line(i,9,y,14,y);line(i,46,y,51,y);line(i,15,7,19,11);line(i,41,33,45,37);line(i,45,7,41,11);line(i,19,33,15,37);}
 else{line(i,8,30,52,30);line(i,12,38,48,38);line(i,30,2,30,12);line(i,25,i==0?7:7,30,i==0?2:12);line(i,35,7,30,i==0?2:12);line(i,13,15,17,19);line(i,47,15,43,19);}
 }
 int active=2;bool ready=true;
 struct Action{MoodView* self;int i;};Action actions[4]{};
 static constexpr unsigned colors[4]={0xefae79,0xf5d77c,0xe7a16c,0xa0aed7};
 static void click(lv_event_t* e){auto* a=static_cast<Action*>(lv_event_get_user_data(e));auto* v=a->self;if(!v->ready)return;if(v->send)v->send(a->i);else v->sync(a->i,true);}
 void paint(){if(!root)return;for(int i=0;i<4;i++){bool on=ready&&active==i;lv_obj_set_style_bg_color(tiles[i],lv_color_hex(on?0x252525:0x161616),0);lv_obj_set_style_border_color(tiles[i],lv_color_hex(on?colors[i]:0x414141),0);for(int j=0;j<counts[i];j++)lv_obj_set_style_line_color(strokes[i][j],lv_color_hex(on?colors[i]:0x666666),0);lv_obj_set_style_text_color(labels[i],lv_color_hex(on?0xdddddd:0x777777),0);}}
public:
 static constexpr const char* names[4]={"Morgen","Dag","Kveld","Natt"};
 void connect(Send cb){send=cb;ready=false;active=-1;}
 void sync(int i,bool enabled){if(i==active&&enabled==ready)return;active=i;ready=enabled;paint();}
 void unmount(){root=nullptr;send=nullptr;}
 void mount(lv_obj_t* p){root=p;lv_obj_set_style_bg_color(p,lv_color_hex(0x0b0b0b),0);lv_obj_remove_flag(p,LV_OBJ_FLAG_SCROLLABLE);swipeHandle(p,320);
 for(int i=0;i<4;i++){auto* o=tiles[i]=lv_obj_create(p);lv_obj_remove_style_all(o);lv_obj_set_pos(o,12,30+i*112);lv_obj_set_size(o,296,104);lv_obj_set_style_bg_opa(o,LV_OPA_COVER,0);lv_obj_set_style_radius(o,12,0);lv_obj_set_style_border_width(o,1,0);lv_obj_remove_flag(o,LV_OBJ_FLAG_SCROLLABLE);actions[i]={this,i};lv_obj_add_event_cb(o,click,LV_EVENT_CLICKED,&actions[i]);
 icons[i]=lv_obj_create(o);lv_obj_remove_style_all(icons[i]);lv_obj_set_size(icons[i],60,44);lv_obj_remove_flag(icons[i],LV_OBJ_FLAG_CLICKABLE);lv_obj_remove_flag(icons[i],LV_OBJ_FLAG_SCROLLABLE);lv_obj_align(icons[i],LV_ALIGN_TOP_MID,0,12);icon(i);
 labels[i]=lv_label_create(o);lv_label_set_text(labels[i],names[i]);lv_obj_set_style_text_font(labels[i],&lv_font_montserrat_20,0);lv_obj_align(labels[i],LV_ALIGN_BOTTOM_MID,0,-12);
 }paint();}
};
}
