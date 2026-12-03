#include "Engine.h"
#include "keys.h"
#include "player.h"
#include "Enemy.h"
#include <bitset>
#include <math.h>
#include "Emitter.h"
#include "glPrint.h"


// Function prototypes
void mykeyboardhandler(GLFWwindow*, int, int, int, int);
void deleteSnowFlakes(GLFWwindow* window, double tDelta);
void myRender(GLFWwindow* window);

// Global Variables

std::bitset<5>keys{ 0x0 };
glm::vec2 gravity = glm::vec2(0.0f, -0.5f);

// text variables

GLuint myFontNormal = 0;
GLuint myFontUnderline = 0;


int main(void) {

	// Initialise the engine (create window, setup OpenGL backend)
	int initResult = engineInit("GDV4002 - Applied Maths for Games", 1024, 1024, 5.0f);

	// If the engine initialisation failed report error and exit
	if (initResult != 0) {

		fprintf(stderr, "Cannot setup game window!!!\n");
		return initResult; // exit if setup failed
	}

	myFontNormal = glBuildFont(L"Consolas", 24);
	myFontUnderline = glBuildFont(L"Aptos", 24, GLFONT_STYLE::BOLD | GLFONT_STYLE::UNDERLINE);

	// setup rendering properties
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthFunc(GL_ALWAYS);

	//
	// Setup game scene objects here
	//

	GLuint playerTexture = loadTexture("Resources\\Textures\\player1_ship.png");
	Player* mainPlayer = new Player(glm::vec2(-1.5f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), playerTexture, 1.0f);
    addObject("player", mainPlayer);

	// 1. Load enemy texture  
	GLuint enemyTexture = loadTexture("Resources\\Textures\\alien01.png");

	// 2. Create enemy objects 
	Enemy* enemy1 = new Enemy(glm::vec2(0.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(45.0f));
	Enemy* enemy2 = new Enemy(glm::vec2(1.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(90.0f));
	Enemy* enemy3 = new Enemy(glm::vec2(2.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(60.0f));

	// Add enemy objects to the engine 
	addObject("enemy1", enemy1);
	addObject("enemy2", enemy2);
	addObject("enemy3", enemy3);

	Emitter* emitter = new Emitter(glm::vec2(0.0f, getViewplaneHeight() / 2.0f * 1.2f), glm::vec2(getViewplaneWidth() / 2.0f, 0.0f), 0.05f);
	addObject("emitter", emitter);

	//
	// Set callback functions
	// 
	setKeyboardHandler(mykeyboardhandler);
	listGameObjectKeys();
	listObjectCounts();
	setUpdateFunction(deleteSnowFlakes, false);
	

	// Enter main loop - this handles update and render calls
	engineMainLoop();

	// When we quit (close window for example), clean up engine resources
	engineShutdown();

	// return success :)
	return 0;
}

void mykeyboardhandler(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	// if key was pressed
	if (action == GLFW_PRESS)
	{
		// which key?
		switch (key)
		{
		case GLFW_KEY_ESCAPE:
			// quit the window
			glfwSetWindowShouldClose(window, true);
			break;
		case GLFW_KEY_W:
		    keys[key::W] = true;
			break;
		case GLFW_KEY_S:
			keys[key::S] = true;
			break;
		case GLFW_KEY_A:
			keys[key::A] = true;
			break;
		case GLFW_KEY_D:
			keys[key::D] = true;
			break;
		}
	}
	else if (action == GLFW_RELEASE)
	{
		// key release events
		switch (key)
		{
		case GLFW_KEY_W:
			keys[key::W] = false;
			break;
		case GLFW_KEY_S:
			keys[key::S] = false;
			break;
		case GLFW_KEY_A:
			keys[key::A] = false;
			break;
		case GLFW_KEY_D:
			keys[key::D] = false;
			break;
		}
	}
}

void deleteSnowFlakes(GLFWwindow* window, double tDelta)
{
	GameObjectCollection snowflakes = getObjectCollection("snowflake");

	for (int i = 0; i < snowflakes.objectCount; i++)
	{
		if (snowflakes.objectArray[i]->position.y < -(getViewplaneHeight() / 2.0f))
		{
			deleteObject(snowflakes.objectArray[i]);
		}
	}
}

void myRender(GLFWwindow* window)
{
	glSetCurrentFont(myFontUnderline);
	glColor3f(1.0f, 1.0f, 1.0f);
	glRasterPos2f(0.0f, 0.0f);
	glPrint("WHATS UP NIGHT CITY!");
}
