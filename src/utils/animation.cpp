#include "utils/animation.hpp"
Animator::Animator() : animations(50), transformations(50) {}

Slot Animator::CreateAnimation(Animation animation, std::optional<Slot> key){
	return this->animations.Insert(animation);
}

Slot Animator::CreateTransformation(Transformation transformation){
	return this->transformations.Insert(transformation);
}

void Animator::incrementFrames(){
	for(Animation &animation: this->animations.values){
		const u8 anim_tick_rate = this->ticks / animation.speed;
		if(this->ticks)
	}
	this->ticks = (this->ticks + 1) % 60;
}
