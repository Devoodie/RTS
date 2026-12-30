#ifndef RTS_GRID_H
#define RTS_GRID_H

#include <expected>
#include <unordered_map>
#include <forward_list>
#include <vector>
#include <cstdint>
#include <queue>
#include <cmath>

#include <utils/slotmap.hpp>

extern "C" {
#include"raylib.h"
}

class Unit;
class Building;

enum class HexType{
	kGrass = 0,
	kMountainGrass,
};

class HexSpace {	
	public:
		HexSpace *neighbors[6] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
		Vector2 vertices[6];

		Vector2 indices;
		// 16 may not be necessary 
		std::optional<Slot> occupier_key;
		std::optional<Slot> structure_key;

		float x_position;
		float y_position;

		float move_cost = 1;

		int env_defense;
		bool operator==(const HexSpace& other) const {
			return x_position == other.x_position && y_position == other.y_position;
		}

		HexType hex_type = HexType::kGrass;
	HexSpace();
};

extern Font default_font;


enum cardinals {
	NORTH_EAST = 0,
	EAST = 1,
	SOUTH_EAST = 2,
	SOUTH_WEST = 3,
	WEST = 4, 
	NORTH_WEST = 5,
};

constexpr int ScreenWidth = 1920;  
constexpr int ScreenHeight = 1080;

namespace hexdata{

extern float radius; 
extern float inradius; 

}

namespace texture{

extern std::unordered_map<int, Texture2D> texture_map;

enum textures {
	kGrassHex = 0,
	kGrassBorder,
	kDarkSolider,
	kFireButton,
	kFireButtonUnusable,
	kMoveButton,
	kMoveButtonUnusable,
	kCaptureButton,
	kCaptureButtonUnusable,
	kEndButton,
	kInfoRect,
	kHQ,
	kWarehouse,
	kMountain,
};

void initAssets();

}

enum class PathingError {
	NoPathFound,
	NullPointerArgument,
};

struct Node {
	HexSpace const* parent = nullptr;
	HexSpace* hex; 
	uint16_t tentative_cost = 65535; 
	uint16_t f_cost = 0;
	bool visited = false;
};	

struct CompareNodePtr{
	bool operator()(const Node* lhs, const Node *rhs){
		return lhs->f_cost > rhs->f_cost;
	};
};

class Grid {

	//min heap returns lowest cost Node 
	std::priority_queue<Node*, std::vector<Node*>, CompareNodePtr> open_list; 

	//quick Node lookups
	std::unordered_map<const HexSpace*, Node> pathing_nodes;

	const std::optional<std::unordered_map<const HexSpace*, Node>>& unit_move_range;

	std::forward_list<HexSpace const*> ReconstructPath(const Node &node);

	public:

		std::vector<std::vector<HexSpace>> grid_space;

		Grid(const int row, const int col, const std::optional<std::unordered_map<const HexSpace*, Node>> &mv_range);

		void renderStructures(const SlotMap<Building> &buildings, const bool debug);

		void renderUnits(const SlotMap<Unit> &units, const bool debug);

		void renderGrid(const std::vector<std::vector<HexSpace>> &grid, const bool debug);

		std::expected<std::forward_list<const HexSpace*>, PathingError> Astar(const HexSpace *const src_hex, const HexSpace * const dest_hex);

		//dijkstras
		std::expected<std::unordered_map<const HexSpace*, Node>, PathingError> GetMoveRange(const HexSpace *const src_hex, const Unit *const unit_ptr);
};

#endif
