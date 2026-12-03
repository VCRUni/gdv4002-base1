#pragma once

#include "GameObject2D.h"
#include <random>

class Emitter :public GameObject2D
{
private:
	float emitTimeInterval;
	float emitCounter;

	unsigned long long particleNumber; //monotonically increasing particle index number

	GLuint snowflakes[8];

	//random  number generator
	std::mt19937 gen;

	//random number distribution
	std::uniform_int_distribution<int>spriteDist;
	std::uniform_real_distribution<float>normDist;
	std::uniform_real_distribution<float>massDist, scaleDist;
public:
	Emitter(glm::vec2 initPosition, glm::vec2 initSize, float emitTimeInterval);

	void update(double tDelta) override;
	void render() override;
};
