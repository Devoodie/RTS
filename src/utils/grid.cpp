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

Grid::Grid(const int row, const int col, const std::optional<std::unordered_map<const HexSpace*, Node>> &mv_range) : grid_space(row, std::vector<HexSpace>(col)), unit_move_range(mv_range) { 
	const uint16_t hex_amount = row * col;
	this->pathing_nodes.reserve(hex_amount);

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
			this->pathing_nodes[CurrentHex] = Node{ .hex = CurrentHex};
			//cannot traverse off of the map 
		

			//remember, our hexagons are represented in a matrix
			//the origin is the top left or first index
			//therefore, north (or up) is -1 and south (down) is + 1 
		
			//left
 
			int west_ind = (i % 2 == 0) ? (j - 1) : j;
			int east_ind = (i % 2 == 0) ? j : (j + 1);

			if(j != 0){
				CurrentHex->neighbors[WEST] = &grid_space[i][j - 1];
				if (i != row - 1) CurrentHex->neighbors[SOUTH_WEST] = &grid_space[i + 1][west_ind];
 				if( i != 0) CurrentHex->neighbors[NORTH_WEST] = &grid_space [i - 1][west_ind];
			} 
			
			//right
			if(j != col - 1){
				CurrentHex->neighbors[EAST] = &grid_space[i][j + 1];
				if(i != row - 1)CurrentHex->neighbors[SOUTH_EAST] = &grid_space[i + 1][east_ind];
				if (i != 0) CurrentHex->neighbors[NORTH_EAST] = &grid_space[i - 1][east_ind];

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
void Grid::renderStructures(const SlotMap<Building> &buildings, const bool debug){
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
		const std::vector<std::vector<HexSpace>> &grid_space, 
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

			const HexSpace *current_hex = &grid_space[i][j];
			hexagon_rectangle.x = current_hex->x_position - hexdata::inradius; 
			hexagon_rectangle.y = current_hex->y_position - hexdata::radius - y_offset; 

			DrawTexturePro(texture_map[kGrassHex], source_rectangle , hexagon_rectangle, hex_pos, 0, RAYWHITE);

			//draw 3d border
			if(j == 0 or j == grid_space[i].size() - 1 or i == grid_space.size() - 1){

				border_rectangle.x = hexagon_rectangle.x + hexdata::inradius - (std::sqrt(3) / 2)  * hexdata::radius;
				border_rectangle.y = hexagon_rectangle.y + hexdata::radius + hexdata::radius / 2;

				source_rectangle.width = float(texture_map[kGrassBorder].width);
				source_rectangle.height = float(texture_map[kGrassBorder].height);

				DrawTexturePro(texture_map[kGrassBorder], source_rectangle , border_rectangle, hex_pos, 0, RAYWHITE);

			}

			//draw mountain
			if(current_hex->hex_type == HexType::kMountainGrass){
				source_rectangle.width = float(texture_map[kMountain].width);
				source_rectangle.height = float(texture_map[kMountain].height);

				DrawTexturePro(texture_map[kMountain], source_rectangle , hexagon_rectangle, hex_pos, 0, RAYWHITE);
			}

			if(this->unit_move_range.has_value() and this->unit_move_range->contains(current_hex)){
				Vector2 center = {
					.x = current_hex->x_position,
					.y = current_hex->y_position
				};
				Color highlight = {
					.r = 144,
					.g = 213,
					.b = 255,
					.a = 100,
				};
				DrawPoly(center, 6, hexdata::radius, 90, highlight);
			}

			if (debug){ 
			    DrawRectangleLines(
					    hexagon_rectangle.x, 
					    hexagon_rectangle.y, 
					    hexagon_rectangle.width, 
					    hexagon_rectangle.height, 
					    RED);
			    DrawCircle(current_hex->x_position, current_hex->y_position, 3.0, RED);

			    for(int i = 0; i < 6; ++i){
				    DrawCircle(current_hex->vertices[i].x, current_hex->vertices[i].y, 3.0, RED);
			    }
			}
		}
	}
}

int getHeuristicDistance(const HexSpace &a, const HexSpace &b) {
	return static_cast<int>((std::sqrt(std::pow(a.x_position - b.x_position, 2) + std::pow(a.y_position - b.y_position, 2))) / ( 2 * hexdata::radius));
}

std::forward_list<const HexSpace*> Grid::ReconstructPath(const Node &node) {
	std::forward_list<const HexSpace*> list;

	list.push_front(node.hex);
	Node *current_node = &this->pathing_nodes[node.parent];

	while (current_node->parent != nullptr) {
		list.push_front(current_node->hex);
		current_node = &this->pathing_nodes[current_node->parent];
	}
	std::cout << "PATH:\n";
	for(auto hex : list){
		std::cout << "HEX X: " << hex->x_position << ", HEX Y: " << hex->y_position << "\n";
	};

	return list;
}


std::expected<std::forward_list<HexSpace const*>, PathingError> Grid::Astar(const HexSpace *const src_hex, const HexSpace *const dest_hex){
	HexSpace const* current_hex = src_hex;
	Node* current_node = &this->pathing_nodes[current_hex];

	current_node->tentative_cost = 0;
	current_node->f_cost = getHeuristicDistance(*current_hex, *dest_hex);

	open_list.push(current_node);

	while (!this->open_list.empty()) { 
		current_node = open_list.top();
		open_list.pop();
		current_hex = current_node->hex;

		if(current_node->visited) continue;
		current_node->visited = true;

		if(current_hex == dest_hex) {
			auto path = this->ReconstructPath(*current_node);
			for(auto &node : this->pathing_nodes){
				node.second.parent = nullptr;
				node.second.visited = false;
				node.second.tentative_cost = 65535;
				node.second.f_cost = 0;
			}

			while (!this->open_list.empty()) {
				open_list.pop();
			}

			return path;
		}

		for (const HexSpace* hex: current_hex->neighbors){
			if(hex == nullptr) continue;

			Node *neighbor = &this->pathing_nodes[hex];
			const uint16_t updated_tentative = current_node->tentative_cost + hex->move_cost;

			if(neighbor->visited == true and !(updated_tentative < neighbor->tentative_cost)){
				continue;
			} else if(updated_tentative < neighbor->tentative_cost){
				neighbor->tentative_cost = updated_tentative;
				neighbor->f_cost = neighbor->tentative_cost + getHeuristicDistance(*hex, *dest_hex);
				neighbor->visited = false;
				neighbor->parent = current_hex;
				open_list.push(neighbor);
			}
		};
	}

	for(auto &node : this->pathing_nodes){
		node.second.parent = nullptr;
		node.second.visited = false;
		node.second.tentative_cost = 65535;
		node.second.f_cost = 0;
	}

	while (!this->open_list.empty()) {
		open_list.pop();
	}

	return std::unexpected(PathingError::NoPathFound); //err
}

//std::expected<std::vector<Grid::Node>, PathingError>
//pretty much like astar but we're going to ignore the heuristic portion
std::expected<std::unordered_map<const HexSpace*, Node>, PathingError> Grid::GetMoveRange(const HexSpace *const src_hex, const Unit *const unit_ptr){

	if(src_hex == nullptr or unit_ptr == nullptr) return std::unexpected(PathingError::NullPointerArgument);

	HexSpace const* current_hex = src_hex;
	Node* current_node = &this->pathing_nodes[current_hex];

	std::unordered_map<const HexSpace*, Node> nodes;

	int size = 0;

	for(int i =  0; i < unit_ptr->move_speed; ++i){
		size += 6 * (i + 1);
	}

	nodes.reserve(size);

	current_node->tentative_cost = 0;

	open_list.push(current_node);

	while (!this->open_list.empty()) { 
		current_node = open_list.top();
		open_list.pop();
		current_hex = current_node->hex;

		if(current_node->visited or current_node->tentative_cost > unit_ptr->move_speed) continue;
		current_node->visited = true;

		for (const HexSpace* hex: current_hex->neighbors){
			if(hex == nullptr) continue;

			Node *neighbor = &this->pathing_nodes[hex];
			const uint16_t updated_tentative = current_node->tentative_cost + hex->move_cost;

			if(neighbor->visited == true and !(updated_tentative < neighbor->tentative_cost)){
				continue;
			} else if(updated_tentative < neighbor->tentative_cost){
				neighbor->tentative_cost = updated_tentative;
				neighbor->f_cost = 0;
				neighbor->visited = false;
				neighbor->parent = current_hex;
				open_list.push(neighbor);
			}
		};
	}

	for(auto &node : this->pathing_nodes){
		if(node.second.visited) nodes[node.first] = node.second;
		node.second.parent = nullptr;
		node.second.visited = false;
		node.second.tentative_cost = 65535;
		node.second.f_cost = 0;
	}
	return nodes;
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
	const Texture2D mountain = LoadTexture("../assets/Mountain_Cluster_Main.png");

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

	texture_map[kMountain] = mountain;
}
}
