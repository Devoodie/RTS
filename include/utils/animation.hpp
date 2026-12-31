#pragma once

#include <list>
#include <raylib.h>
#include <utils/slotmap.hpp>
#include <utils/grid.hpp>

class Animation{
	//Texture2D *texture;
	//uint_16 width;
	//uint_8 frame_count;
	//uint_8 current_frame = 0;
};


class MoveHex {
	Vector2* position;
	std::forward_list<const HexSpace*> path;
};

template<class... types>
struct transformation_types : types... {using types::operator()...;};
using Transformations = std::variant<>;

class Transformation{
	//enum transf_type{
	//     kMoveHex,
	//     kHover,
	//}
	//Vector2 *position;
	//std::optional<std::list<Vector2>> target;
};

class Animator{
	//slotmap<Animation> animations;
	//slotmap<Transformation> positions;
	//void incrementFrames();
	//void transformPositions();
	//void cleanUp();
};
