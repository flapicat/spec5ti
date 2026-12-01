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
		m_Ball.OnInit();
	}

	void PongLayer::OnDestroy()
	{
	}

	void PongLayer::OnUpdate(Engine::TimeStep ts)
	{
		if (Engine::Input::IsKeyPressed(Engine::Key::ESCAPE)) {
			Engine::App::Get()->Close();
		}

		if (Engine::Input::IsKeyPressed(Engine::Key::ENTER)) {
			m_Ball.SetVelocity({ 1.0f,1.0f });
		}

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
		m_Ball.OnUpdate(ts);

		CheckCollision(m_Player1, m_Ball);
		CheckCollision(m_Player2, m_Ball);
	}

	void PongLayer::OnRender()
	{
		Engine::Renderer::BeginScene(m_Camera);
		
		m_Player1.OnRender();
		m_Player2.OnRender();
		m_Ball.OnRender();

		Engine::Renderer::DrawLine({ 0, -1 }, { 0, 1 }, { 1, 1, 1, 0.3f }, 0.01f);      // centre line
		Engine::Renderer::EndScene();
	}

	void PongLayer::OnEvent(Engine::Event& e)
	{
	}

	void PongLayer::CheckCollision(Paddle& paddle, Ball& ball)
	{
		glm::vec2 ballPos = ball.GetPosition();
		glm::vec2 ballSize = ball.GetSize();

		glm::vec2 paddlePos = paddle.GetPosition();
		glm::vec2 paddleSize = paddle.GetSize();

		glm::vec2 difference = ballPos - paddlePos;

		glm::vec2 combinedHalfSize = (ballSize + paddleSize) / 2.0f;

		if (std::abs(difference.x) <= combinedHalfSize.x &&
			std::abs(difference.y) <= combinedHalfSize.y)
		{
			glm::vec2 velocity = ball.GetVelocity();

			if ((difference.x < 0 && velocity.x > 0) ||
				(difference.x > 0 && velocity.x < 0))
			{
				velocity.x *= -1.0f;

				float hitPosition = difference.y / (paddleSize.y / 2.0f);

				velocity.y = hitPosition;

				velocity = glm::normalize(velocity);

				ball.SetVelocity(velocity);

				float offset = combinedHalfSize.x;

				ball.SetPosition(glm::vec2(
					paddlePos.x + (difference.x < 0 ? -offset : offset),
					ballPos.y
				));
			}
		}
	}
}