#pragma once

#include <list>
#include <cstdint>

#include <raylib.h>
#include <utils/slotmap.hpp>
#include <utils/grid.hpp>
#include <utils/uints.hpp>

struct Animation{
	Texture2D *texture;
	u16 width;
	u8 frame_count;
	u8 current_frame = 0;
	u8 speed; //frames to play in a secound
};

struct MoveToHex {
	Vector2* position;
	std::forward_list<const HexSpace*> path;
};

struct Hover {
	Vector2* position;
	float amplitude = hexdata::radius / 2;
};

template<class... types>
struct transformation_types : types... {using types::operator()...;};
using Transformation = std::variant<MoveToHex, Hover>;

// class Transformation{
	//enum transf_type{
	//     kMoveHex,
	//     kHover,
	//}
	//Vector2 *position;
	//std::optional<std::list<Vector2>> target;
// };

struct QueueElem {
	Slot key; //slot to replace;
	Transformation animation;
};

class Animator {
	u8 ticks;
	public:
		SlotMap<Animation> animations;
		SlotMap<Transformation> transformations;
		std::forward_list<QueueElem> anim_queue;

		Slot CreateAnimation(Animation animation, std::optional<Slot> key);
		Slot CreateTransformation(Transformation transformation);

		void incrementFrames();
		void transformPositions();
		void cleanUp();

		Animator();
};
