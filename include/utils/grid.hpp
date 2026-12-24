#ifndef RTS_GRID_H
#define RTS_GRID_H

#include <functional>
#include <unordered_map>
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

		int move_cost;
		int env_defense;
		bool operator==(const HexSpace& other) const {
			return x_position == other.x_position && y_position == other.y_position;
		}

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
};

void initAssets();

}

class Grid {
	struct Node {
		HexSpace const* parent = nullptr;
		HexSpace* hex; 
		uint32_t total_cost = 0; 
	};	

	struct CompareNodePtr{
		bool operator()(const Node* lhs, const Node *rhs){
			return lhs->total_cost < rhs->total_cost;
		};
	};

	//min heap returns lowest cost Node 
	std::priority_queue<Node, std::vector<Node>, CompareNodePtr> open_list; 

	//quick Node lookups
	std::unordered_map<const HexSpace*, Node> astar_nodes;
	std::unordered_map<const HexSpace*, bool> astar_visited;

	public:

	std::vector<std::vector<HexSpace>> grid_space;

	Grid(const int row, const int col);

	void renderBuildings(const SlotMap<Building> &buildings, const bool debug);

	void renderUnits(const SlotMap<Unit> &units, const bool debug);

	void renderGrid(std::vector<std::vector<HexSpace>> grid, const bool debug);

	std::vector<const HexSpace*> Astar(const HexSpace &src_hex, const HexSpace &dest_hex);
};
#endif
