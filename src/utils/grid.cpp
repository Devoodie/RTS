#include <cmath>

// #include <iostream>
#include "../../include/utils/grid.hpp"
#include <engine/entities.hpp>
#include <raylib.h>

using namespace texture; 

HexSpace::HexSpace (){
	x_position = 0;
	y_position = 0;
	occupier_key = std::nullopt;
	structure_key = std::nullopt;
	env_defense = 0;
};

Font default_font = {0};

namespace hexdata {

float radius = ScreenWidth / 24.0;
float inradius = (hexdata::radius * std::sqrtf(3.0) / 2.0);

}

Grid::Grid(const int row, const int col) : grid_space(){ // std::vector<std::vector<HexSpace>> 
	// i is our row (y) index
	// j is our column (x) index
	
	//hexagon math
	// hexdata::radius = ScreenWidth / 24.0;
	// hexdata::inradius = (hexdata::radius * std::sqrtf(3.0)) / 2.0;

	// decide whether positional values should be normalized or not
	float x = hexdata::inradius;
	float y = hexdata::radius * 2;
	

	for(int i = 0; i < row; ++i){

		if (i % 2 == 0) {
			x = hexdata::inradius * 2;
		} else {
			x = hexdata::inradius * 3;
		}

		for(int j = 0; j < col; j++){
			HexSpace *CurrentHex = &grid_space[i][j];
			//cannot traverse off of the map 
		

			//remember, our hexagons are represented in a matrix
			//the origin is the top left or first index
			//therefore, north (or up) is -1 and south (down) is + 1 
		
			//left

			if(j != 0){
				CurrentHex->neighbors[WEST] = &grid_space[i][j - 1];
				if (i != row - 1) CurrentHex->neighbors[SOUTH_WEST] = &grid_space[i + 1][j - 1];
 				if( i != 0) CurrentHex->neighbors[NORTH_WEST] = &grid_space [i - 1][j - 1];
			} 
			
			//right
			if(j != col - 1){
				CurrentHex->neighbors[EAST] = &grid_space[i][j + 1];
				if(i != row - 1)CurrentHex->neighbors[SOUTH_EAST] = &grid_space[i + 1][j + 1];
				if (i != 0) CurrentHex->neighbors[NORTH_EAST] = &grid_space[i - 1][j + 1];

			}

			CurrentHex->x_position = x;
			CurrentHex->y_position = y;

			CurrentHex->indices.x = j;
			CurrentHex->indices.y = i;

			float x_offset = (sqrt(3) / 2) * hexdata::radius;
			float y_offset = hexdata::radius / 2;

			CurrentHex->vertices[0] = { 
				.x = CurrentHex->x_position + x_offset, 
				.y = CurrentHex->y_position + -y_offset,
			};

			CurrentHex->vertices[1] = { 
				.x = CurrentHex->x_position,
				.y = CurrentHex->y_position -(hexdata::radius),
			};

			CurrentHex->vertices[2] = { 
				.x = CurrentHex->x_position - x_offset,
				.y = CurrentHex->y_position + - (y_offset),
			};

			CurrentHex->vertices[3] = { 
				.x = CurrentHex->x_position + - x_offset,
				.y = CurrentHex->y_position + y_offset,
			};

			CurrentHex->vertices[4] = { 
				.x = CurrentHex->x_position,
				.y = CurrentHex->y_position + hexdata::radius,
			};

			CurrentHex->vertices[5] = { 
				.x = CurrentHex->x_position + x_offset,
				.y = CurrentHex->y_position + y_offset,
			};
	
			x += hexdata::inradius * 2.0;
		}
		y += (int) (hexdata::radius * 3) / 2.0;
	}
}

//iterate over building values in slotmap
void Grid::renderBuildings(const SlotMap<Building> &buildings, const bool debug){
	const float draw_width = hexdata::inradius;
	const float draw_height = hexdata::radius;

	const Texture2D hq_texture = texture_map[kHQ];
	const Texture2D warehouse = texture_map[kWarehouse];
	
	Rectangle building_rectangle = {
		.x = 0,
		.y = 0,
		.width = draw_width, 
		.height = draw_height,
	};

	Rectangle source_rectangle = {
		.x = 0,
		.y = 0,
		.width = (float)hq_texture.width,
		.height = (float)hq_texture.height,
	};

	Texture2D current_texture;
	for(Building structure: buildings.values){
		building_rectangle.x = structure.hex->x_position - hexdata::inradius / 2;
		building_rectangle.y = structure.hex->y_position - hexdata::radius / 2;

		if(structure.type == FACTORY){
			current_texture = warehouse;
		} else {
			current_texture = hq_texture;
		}

		source_rectangle.width = (float)current_texture.width;
		source_rectangle.height = (float)current_texture.height;

		DrawTexturePro(current_texture, source_rectangle, building_rectangle, {.x = 0, .y = 0}, 0, RAYWHITE);

		if(debug){
		    DrawRectangleLines(
			    building_rectangle.x, 
			    building_rectangle.y, 
			    building_rectangle.width, 
			    building_rectangle.height, 
			    RED
			    );
		}

	}

}

//add visibility rules
//iterator over unit values in slotmap
void Grid::renderUnits(const SlotMap<Unit> &units, bool debug){
	const float draw_width = hexdata::inradius * 2;
	const float draw_height = hexdata::radius * 2;

	const Texture2D solider_texture = texture_map[kDarkSolider]; 

	Color color;

	Rectangle unit_rectangle = {
		.x = 0,
		.y = 0,
		.width = draw_width / 2, 
		.height = draw_height / 2,
	};

	Rectangle source_rectangle = {
		.x = 0,
		.y = 0,
		.width = (float)solider_texture.width,
		.height = (float)solider_texture.height,
	};

	for(int i = 0; i < units.values.size(); ++i){
		Unit CurrentUnit = units.values[i];

		if(CurrentUnit.atks_left == 0){
			color = GRAY;
		} else {
			color = RAYWHITE;
		}

		unit_rectangle.x = CurrentUnit.render_rect.x;
		unit_rectangle.y = CurrentUnit.render_rect.y;

		source_rectangle.width = float(texture_map[kDarkSolider].width);
		source_rectangle.height = float(texture_map[kDarkSolider].height);

		DrawTexturePro(solider_texture, source_rectangle, unit_rectangle, {.x = 0, .y = 0}, 0, color);

		if(debug){
		    DrawRectangleLines(
			    CurrentUnit.render_rect.x, 
			    CurrentUnit.render_rect.y, 
			    CurrentUnit.render_rect.width, 
			    CurrentUnit.render_rect.height, 
			    RED
			    );
		}
	}
};

void Grid::renderGrid(
		std::vector<std::vector<HexSpace>> grid_space, 
		const bool debug
		){

	const float draw_width = hexdata::inradius * 2;
	const float draw_height = hexdata::radius * 2;

	Rectangle hexagon_rectangle = {
		.x = 0,
		.y = 0,
		.width = draw_width, 
		.height = draw_height,
	};

	Rectangle border_rectangle = {
		.x = 0,
		.y = 0,
		.width = draw_width, 
		.height = float(draw_height / 2.8461538), // the qoutient of the hexagon textures height divided by the borders height
	};

	//TEMPORARY

	int y_offset = 0;
	Rectangle source_rectangle = {
		.x = 0,
		.y = 0,
		.width = 0.0,
		.height = 0.0,
	};


	Vector2 hex_pos = {
	    .x = 0,
	    .y = 0,
	};

	for(int i = 0; i < grid_space.size(); ++i){
		y_offset = 0 * i;

		for(int j = 0; j < grid_space[i].size(); ++j){
			//draw hex
			source_rectangle.width = float(texture_map[kGrassHex].width);
			source_rectangle.height = float(texture_map[kGrassHex].height);

			const HexSpace *CurrentHex = &grid_space[i][j];
			hexagon_rectangle.x = CurrentHex->x_position - hexdata::inradius; 
			hexagon_rectangle.y = CurrentHex->y_position - hexdata::radius - y_offset; 

			DrawTexturePro(texture_map[kGrassHex], source_rectangle , hexagon_rectangle, hex_pos, 0, RAYWHITE);

			//draw border
			if(j == 0 or j == grid_space[i].size() - 1 or i == grid_space.size() - 1){

				border_rectangle.x = hexagon_rectangle.x + hexdata::inradius - (std::sqrt(3) / 2)  * hexdata::radius;
				border_rectangle.y = hexagon_rectangle.y + hexdata::radius + hexdata::radius / 2;

				source_rectangle.width = float(texture_map[kGrassBorder].width);
				source_rectangle.height = float(texture_map[kGrassBorder].height);

				DrawTexturePro(texture_map[kGrassBorder], source_rectangle , border_rectangle, hex_pos, 0, RAYWHITE);

			}

			if (debug){ 
			    DrawRectangleLines(
					    hexagon_rectangle.x, 
					    hexagon_rectangle.y, 
					    hexagon_rectangle.width, 
					    hexagon_rectangle.height, 
					    RED);
			    DrawCircle(CurrentHex->x_position, CurrentHex->y_position, 3.0, RED);

			    for(int i = 0; i < 6; ++i){
				    DrawCircle(CurrentHex->vertices[i].x, CurrentHex->vertices[i].y, 3.0, RED);
			    }
			}
		}
	}
}

int getHeuristicDistance(const HexSpace &a, const HexSpace &b) {
	return static_cast<int>(std::sqrt(std::pow(a.x_position - b.x_position, 2) +
		std::pow(a.y_position - b.y_position, 2)));
}

// Returns a path reconstruction where path[0] is start
std::vector<const HexSpace*> reconstructPath(const Node *currentNode) {
	std::vector<const HexSpace*> wPath;
	std::vector<const HexSpace*> path;

	while (currentNode != nullptr) {
		wPath.push_back(&currentNode->space);
		currentNode = currentNode->parent;
	}

	while (!wPath.empty()) {
		path.push_back(wPath.back());
		wPath.pop_back();
	}

	return path;
}

std::vector<const HexSpace *> Grid::astar(
	const HexSpace &source,
	const HexSpace &destination,
	const std::vector<std::vector<HexSpace>> &grid)
{
	auto closedList = std::vector<Node*>();
	auto openList   = std::vector<Node*>();
	auto nodeList   = std::unordered_map<const HexSpace*, std::unique_ptr<Node>>();
	Node* startNode = nullptr;
	static int maxCost = 9999;

	// Create nodes for each HexSpace in grid, set startNode
	for (auto &x : grid) {
		for (auto &y : x) {
			nodeList.emplace(&y, std::make_unique<Node>(
				Node{
				y,
				nullptr,
				y.move_cost,
					maxCost
			}
			));
		}
	}


	openList.push_back(startNode);

	while (!openList.empty()) {
		// Set currentNode as node with the lowest total cost
		std::ranges::sort(openList, [](const Node* a, const Node* b)
		{
			return a->totalCost() > b->totalCost();
		});

		Node* currentNode = openList.back();

		// Return if destination has been reached
		if (&currentNode->space == &destination) {
			return reconstructPath(currentNode);
		}

		// Move currentNode from open to closed
		closedList.push_back(currentNode);
		openList.pop_back();

		// Establish list of neighbors
		std::vector<Node*> neighbors;
		for (const HexSpace* neighbor : currentNode->space.neighbors) {
			if (neighbor != nullptr &&
				nodeList.contains(neighbor)) {
				neighbors.push_back(nodeList.at(neighbor).get());
				}
		}

		// Check all neighboring nodes
		for (auto &neighbor : neighbors) {
			if (std::ranges::contains(closedList, neighbor)) continue;

			if (neighbor->space.occupier != nullptr &&
				&neighbor->space != &destination) continue;

			const int tentativeCost =
				currentNode->moveCost
				+ getHeuristicDistance(currentNode->space, neighbor->space)
				+ neighbor->space.move_cost;

			if (!std::ranges::contains(openList, neighbor)) {
				openList.push_back(neighbor);
			} else if (tentativeCost > neighbor->moveCost) {
				continue;
			}

			neighbor->parent = currentNode;
			neighbor->moveCost = tentativeCost;
			neighbor->heuristic = getHeuristicDistance(neighbor->space, destination);
		}
	}

	// Return just source on failure
	return std::vector(1, &source);
}

namespace texture {

std::unordered_map<int, Texture2D> texture_map = std::unordered_map<int, Texture2D>();

void initAssets(){

	const Texture2D hex_grass = LoadTexture("../assets/Hex_Grass_Single.png");
	const Texture2D grass_border = LoadTexture("../assets/Hex_Grass_Offset.png");
	const Texture2D dark_solider = LoadTexture("../assets/Dark_Solider.png");
	
	const Texture2D fire_button = LoadTexture("../assets/Fire_Usable.png");
	const Texture2D fire_unusable = LoadTexture("../assets/Fire_Unusable.png");

	const Texture2D move_button = LoadTexture("../assets/Move_Usable.png");
	const Texture2D move_unusable = LoadTexture("../assets/Move_Unusable.png");

	const Texture2D cap_button = LoadTexture("../assets/Capture_Usable.png");
	const Texture2D cap_unusable = LoadTexture("../assets/Capture_Unusable.png");

	const Texture2D end_button = LoadTexture("../assets/End_Clicked.png");
	const Texture2D info_rectangle = LoadTexture("../assets/Info_Rectangle.png");
	const Texture2D hq = LoadTexture("../assets/HQ.png");
	const Texture2D warehouse = LoadTexture("../assets/Warehouse.png");

	default_font = LoadFont("../assets/Badloc_ICG.ttf");

	texture_map[kGrassHex] = hex_grass;
	texture_map[kGrassBorder] = grass_border;
	texture_map[kDarkSolider] = dark_solider;

	texture_map[kFireButton] = fire_button;
	texture_map[kFireButtonUnusable] = fire_unusable;

	texture_map[kMoveButton] = move_button;
	texture_map[kMoveButtonUnusable] = move_unusable;

	texture_map[kCaptureButtonUnusable] = move_unusable;

	texture_map[kCaptureButton] = cap_button;
	texture_map[kCaptureButtonUnusable] = cap_unusable;

	texture_map[kEndButton] = end_button;
	texture_map[kInfoRect] = info_rectangle;
	texture_map[kHQ] = hq;
	texture_map[kWarehouse] = warehouse;
}
}
