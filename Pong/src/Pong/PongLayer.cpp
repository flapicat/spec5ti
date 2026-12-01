#include "PongLayer.h"

namespace Pong
{
	PongLayer::PongLayer()
		:m_Camera{ -Engine::App::Get()->GetWindow()->GetAspectRatio(), Engine::App::Get()->GetWindow()->GetAspectRatio(), -1.0f, 1.0f }
	{
	}

	PongLayer::~PongLayer()
	{
	}

	void PongLayer::OnInit()
	{
		m_Player1.OnInit(glm::vec2(-1.5f,0.0f),glm::vec2(0.05, 0.6));
		m_Player2.OnInit(glm::vec2(1.5f,0.0f),glm::vec2(0.05, 0.6));
	}

	void PongLayer::OnDestroy()
	{
	}

	void PongLayer::OnUpdate(Engine::TimeStep ts)
	{
		if (Engine::Input::IsKeyPressed(Engine::Key::W)) {
			m_Player1.MoveUp(ts);
		}
		if (Engine::Input::IsKeyPressed(Engine::Key::S)){
			m_Player1.MoveDown(ts);
		}
		if (Engine::Input::IsKeyPressed(Engine::Key::UP)) {
			m_Player2.MoveUp(ts);
		}
		if (Engine::Input::IsKeyPressed(Engine::Key::DOWN)) {
			m_Player2.MoveDown(ts);
		}
	}

	void PongLayer::OnRender()
	{
		Engine::Renderer::BeginScene(m_Camera);
		m_Player1.OnRender();
		m_Player2.OnRender();
		Engine::Renderer::DrawLine({ 0, -1 }, { 0, 1 }, { 1, 1, 1, 0.3f }, 0.01f);      // centre line
		Engine::Renderer::EndScene();
	}

	void PongLayer::OnEvent(Engine::Event& e)
	{
	}
}