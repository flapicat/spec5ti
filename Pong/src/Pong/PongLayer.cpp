#include "PongLayer.h"

namespace Pong
{
	PongLayer::PongLayer()
		:m_Camera{ -16.0f / 9.0f, 16.0f / 9.0f, -1.0f, 1.0f }
	{
	}

	PongLayer::~PongLayer()
	{
	}

	void PongLayer::OnInit()
	{
	}

	void PongLayer::OnDestroy()
	{
	}

	void PongLayer::OnUpdate(Engine::TimeStep ts)
	{
	}

	void PongLayer::OnRender()
	{
		Engine::Renderer::BeginScene(m_Camera);
		Engine::Renderer::DrawQuad({ -1.6f, 0.0f }, { 0.05f, 0.4f }, { 1, 1, 1, 1 }); // paddle
		Engine::Renderer::DrawLine({ 0, -1 }, { 0, 1 }, { 1, 1, 1, 0.3f }, 0.01f);      // centre line
		Engine::Renderer::EndScene();
	}

	void PongLayer::OnEvent(Engine::Event& e)
	{
	}
}