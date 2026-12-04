#pragma once
#include "../src/smarthus/room_model.h"
#include <array>
#include <algorithm>
class MockRoom final : public smarthus::RoomModel {
 std::array<smarthus::Light,3> lights{{{"Light A",true,75},{"Light B",false,50},{"Light C",true,30}}};
public:
 smarthus::Light light(std::size_t i) const override { return lights.at(i); }
 void toggle(std::size_t i) override { auto& l=lights.at(i); l.on=!l.on; if(l.on && !l.brightness) l.brightness=100; }
 void dim(std::size_t i,int p) override { auto& l=lights.at(i); l.brightness=std::max(0,std::min(100,p)); l.on=l.brightness>0; }
};
