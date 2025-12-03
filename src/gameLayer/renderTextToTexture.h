#pragma once
#include <gl2d/gl2d.h>


struct RenderText
{

	gl2d::FrameBuffer frameBuffer;
	gl2d::Font font;
	gl2d::Renderer2D renderer;

	void init();

	void start();

	void end(glm::vec2 oldWindowMetrics);

	void renderTitle(const char *text);

	void renderLife(int life, int maxLife);

	void renderAttack(int x);

	void renderCost(int x);

	void renderTextInBox(const char *c, glm::vec4 box);

};



