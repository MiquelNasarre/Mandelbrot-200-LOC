#include "chaotic_customs.h"
#include <cmath>

static const char* screenshot_save_path = R"(C:\Users\PC\Desktop\Mandelbrot.bmp)";

class Mandelbrot : public Drawable
{
public:
	Mandelbrot()
	{
		isInit = true;
		_float4vector vertexs[4] =
		{
			{ -1.f,-1.f, 1.f, 1.f },
			{  1.f,-1.f, 1.f, 1.f },
			{ -1.f, 1.f, 1.f, 1.f },
			{  1.f, 1.f, 1.f, 1.f },
		};
		unsigned int indexs[6] = { 0u,2u,1u,1u,2u,3u };

		_float4color coloring[] =
		{
			{ 0.0f, 0.0f, 0.0f, 000.f },
			{ 1.0f, 1.0f, 1.0f, 220.f },
			{ 0.5f, 0.7f, 0.8f, 200.f },
			{ 0.0f, 0.8f, 0.5f, 180.f },
			{ 0.0f, 1.0f, 1.0f, 160.f },
			{ 1.0f, 0.5f, 1.0f, 140.f },
			{ 1.0f, 0.0f, 1.0f, 120.f },
			{ 0.0f, 1.0f, 1.0f, 100.f },
			{ 0.5f, 0.0f, 1.0f, 090.f },
			{ 0.1f, 0.6f, 1.0f, 080.f },
			{ 1.0f, 0.0f, 0.0f, 070.f },
			{ 1.0f, 0.5f, 0.0f, 060.f },
			{ 1.0f, 1.0f, 0.0f, 050.f },
			{ 0.5f, 0.5f, 0.5f, 040.f },
			{ 0.8f, 0.2f, 0.0f, 030.f },
			{ 0.5f, 0.1f, 0.7f, 020.f },
			{ 0.0f, 0.6f, 0.9f, 015.f },
			{ 0.7f, 1.0f, 0.0f, 010.f },
			{ 0.8f, 0.6f, 0.0f, 005.f },
			{ 1.0f, 0.0f, 0.0f, 000.f },
		};
		INPUT_ELEMENT_DESC ied[1] =
		{
			{ "Position", _4_FLOAT },
		};
		AddBind(new VertexBuffer(vertexs, 4u));
		AddBind(new IndexBuffer(indexs, 6u));
		AddBind(new ConstantBuffer(&coloring, PIXEL_CONSTANT_BUFFER));
		AddBind(new PixelShader(SHADERS_DIR L"MandelbrotPS.cso"));
		AddBind(new InputLayout(ied, 1u, AddBind(new VertexShader(SHADERS_DIR L"MandelbrotVS.cso"))));
		AddBind(new Topology(TRIANGLE_LIST));
	}
};

void eventManager(Window& window)
{
	static Image screenshot;
	static bool dragging = false, ctrl_pressed = false;
	static Vector2i lastPos = {};
	static float scale = 450.f;
	static Vector3f center = { -0.5f,0.f,0.f };
	Vector2i movement = Mouse::getPosition() - lastPos;
	lastPos = Mouse::getPosition();

	// Full screen shortcuts
	if (Keyboard::isKeyPressed(0x7A    /*VK_F11*/)) window.setFullScreen( true);
	if (Keyboard::isKeyPressed(0x1B /*VK_ESCAPE*/)) window.setFullScreen(false);

	// Ctrl + S to screenshot
	if (!Keyboard::isKeyPressed(0x11 /*VK_CONTROL*/))
		ctrl_pressed = false;
	else if (!Keyboard::isKeyPressed('S'))
		ctrl_pressed = true;
	if (ctrl_pressed && Keyboard::isKeyPressed('S'))
	{
		ctrl_pressed = false;
		window.scheduleFrameCapture(&screenshot);
	}

	// Save screenshot
	if (screenshot.width())
	{
		screenshot.save(screenshot_save_path);
		screenshot.reset(0,0);
	}

	//	Mouse events
	if (Mouse::isButtonPressed(Mouse::Left) && !dragging) dragging = true;
	else if (!Mouse::isButtonPressed(Mouse::Left)) dragging = false;
	else center += 2.f * Vector3f((float)-movement.x, (float)movement.y, 0.f) / scale;

	float factor = powf(1.1f, Mouse::getWheel() / 120.f);
	scale *= factor;
	Vector2f centerDisplacement = (1.f - factor) * Vector2f(2 * lastPos - window.getDimensions()) / scale;
	center += Vector3f(-centerDisplacement.x, centerDisplacement.y, 0.f);

	//  Update window data
	window.setCenter(center);
	window.setScale(scale);
	window.setTitle("Mandelbrot  -  %u fps", unsigned(Window::getFramerate() + 0.5f));
}

void __stdcall WinMain()
{
	WINDOW_DESC win_desc = { "Mandelbrot" }; win_desc.window_dim = { 1080,720 };
	Window window(&win_desc);
	window.setIcon(PROJECT_DIR "resources/mandelbrot.ico");
	Mandelbrot mandy;

	while (Window::processEvents() != window.getID())
	{
		// Run event manager.
		eventManager(window);
		// Draw Mandelbrot.
		mandy.Draw();
		// Push new frame.
		window.pushFrame();
	}
}