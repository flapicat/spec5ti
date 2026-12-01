#include "Ball.h"

namespace Pong {


	void Ball::OnInit(const glm::vec2& pos, const glm::vec2& size) {
		m_Position = pos;
		m_Size = size;
	}

	void Ball::OnUpdate(Engine::TimeStep ts) {

		m_Position.x += m_Velocity.x * m_MoveSpeed * ts;
		m_Position.y += m_Velocity.y * m_MoveSpeed * ts;
		auto aspectRatio = Engine::App::Get()->GetWindow()->GetAspectRatio();
		if (m_Position.y <= -1 + m_Size.y / 2) {
			m_Velocity.y *= -1;
		}
		if (m_Position.y >= 1 - m_Size.y / 2) {
			m_Velocity.y *= -1;
		}
		if (m_Position.x <= -aspectRatio + m_Size.x / 2) {
			m_Velocity.x *= -1;
		}			   
		if (m_Position.x >= aspectRatio - m_Size.x / 2) {
			m_Velocity.x *= -1;
		}
	}

	void Ball::OnRender(){
		Engine::Renderer::DrawQuad(m_Position, m_Size, m_Color);
	}
}