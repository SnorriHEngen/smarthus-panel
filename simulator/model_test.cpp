#include "mock_room.h"
int main() {
 MockRoom room;
 if(!room.light(0).on) return 1;
 room.toggle(0); if(room.light(0).on) return 2;
 room.dim(0,42); if(!room.light(0).on || room.light(0).brightness!=42) return 3;
 room.dim(0,0); if(room.light(0).on) return 4;
 room.dim(1,150); if(room.light(1).brightness!=100) return 5;
 return 0;
}
