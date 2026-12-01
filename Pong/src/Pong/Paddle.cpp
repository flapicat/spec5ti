#include "Paddle.h"

namespace Pong {
	void Paddle::OnInit(const glm::vec2& pos, const glm::vec2& size) {
		m_Position = pos;
		m_Size = size;
	}

	void Paddle::MoveUp(Engine::TimeStep ts){
		m_Position.y += 1.0f * m_MoveSpeed * ts;
		if (m_Position.y >= 1 - m_Size.y/2) {
			m_Position.y = 1 - m_Size.y/2;
		}
	}

	void Paddle::MoveDown(Engine::TimeStep ts){
		m_Position.y += -1.0f * m_MoveSpeed * ts;
		if (m_Position.y <= -1 + m_Size.y / 2) {
			m_Position.y = -1 + m_Size.y / 2;
		}
	}

	void Paddle::OnRender(){
		Engine::Renderer::DrawQuad(m_Position, m_Size, m_Color);
	}
}