#pragma once
#include <cstddef>
namespace smarthus {
struct Light { const char* name; bool on; int brightness; };
class RoomModel {
public:
 virtual ~RoomModel() = default;
 virtual Light light(std::size_t index) const = 0;
 virtual void toggle(std::size_t index) = 0;
 virtual void dim(std::size_t index, int percent) = 0;
};
}
