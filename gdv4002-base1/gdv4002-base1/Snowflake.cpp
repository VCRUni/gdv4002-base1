#include "Snowflake.h"

extern glm::vec2 gravity;

Snowflake::Snowflake(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, float mass, float angleChangePerSecond) :
	GameObject2D(initPosition, initOrientation, initSize, initTextureID)
{
	this->mass = mass;
	velocity = glm::vec2(0.0f, 0.0f);

	this->angleChangePerSecond = angleChangePerSecond;
}

void Snowflake::update(double tDelta)
{
	// add gravity
	glm::vec2 F = gravity;

	// calculate acceleration
	glm::vec2 accel = F * (1.0f / mass);

	// update velocity
	velocity = velocity + accel * (float)tDelta;

	// update position
	position = position + velocity * (float)tDelta;

	// rotation
	orientation += angleChangePerSecond * (float)tDelta;
}