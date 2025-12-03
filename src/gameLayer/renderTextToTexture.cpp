#include "renderTextToTexture.h"
#include <string>
#include <gameRules/units.h>

void RenderText::init()
{
		
	font.createFromFile(RESOURCES_PATH "ANDYB.TTF");

	frameBuffer.create(1200, 1800);

	renderer.create();

	renderer.updateWindowMetrics(1200, 1800);

}

void RenderText::start()
{
	glClearColor(0, 0, 0, 0);
	frameBuffer.clear();
}

void RenderText::end(glm::vec2 oldWindowMetrics)
{
	renderer.flushFBO(frameBuffer);
	glViewport(0, 0, oldWindowMetrics.x, oldWindowMetrics.y);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
}

void RenderText::renderTitle(const char *text)
{
	renderTextInBox(text, {0,0,1200,230});
}

void RenderText::renderLife(int life, int maxLife)
{
	std::string s = std::to_string(life);

	renderTextInBox(s.c_str(), {250,1560,230,230});

}

void RenderText::renderAttack(int x)
{
	std::string s = std::to_string(x);

	renderTextInBox(s.c_str(), {850,1560,230,230});

}

void RenderText::renderCost(int x)
{
	std::string s = std::to_string(x);

	renderTextInBox(s.c_str(), {980,300,200,200});
}

void RenderText::renderTextInBox(const char *c, glm::vec4 box)
{
	//renderer.renderRectangle(box, {1,0,0,0.4});

	auto size = renderer.determineTextRescaleFitSmaller(c, font, box, 200);

	glm::vec2 boxCenter = glm::vec2{box.x + box.z / 2, box.y + box.w / 2};

	renderer.renderText(boxCenter, c, font, {0.2,0.2,0.2,1}, size, 4, 3, true,
		{0,0,0,0});

}
