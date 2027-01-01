#include "utils/animation.hpp"
Animator::Animator() : animations(50), transformations(50) {}

Slot Animator::CreateAnimation(Animation animation, std::optional<Slot> &key){
	if(this->animations[key]){
		this->animations[key] = animation;
		return key.value();
	}
	return this->animations.Insert(animation);
}

Slot Animator::CreateTransformation(Transformation transformation, std::optional<Slot> &key){
	if(this->animations[key]){
		this->animations[key] = animation;
		return key.value();
	}
	return this->transformations.Insert(transformation);
}

void Animator::incrementFrames(){
	for(Animation &animation: this->animations.values){
		const u8 anim_tick_rate = this->ticks / animation.speed;

		if(this->ticks % anim_tick_rate == 0){
			animation.current_frame = (animation.current_frame + 1) % animation.frame_count;
		}
	}
	this->ticks = (this->ticks + 1) % 60;
}
