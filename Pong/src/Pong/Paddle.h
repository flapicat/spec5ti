#pragma once
#include "Engine/Engine.h"

#include <glm/glm.hpp>

namespace Pong {
	class Paddle
	{
	public:
		Paddle() = default;
		~Paddle() = default;
		void OnInit(const glm::vec2& pos, const glm::vec2& size);
		void MoveUp(Engine::TimeStep ts);
		void MoveDown(Engine::TimeStep ts);
		void OnRender();

		inline const glm::vec2& GetPosition() const { return m_Position; }
		inline const glm::vec2& GetSize() const { return m_Size; }
		inline void SetColor(const glm::vec4& color) { m_Color = color; };
	private:
		float m_MoveSpeed = 2.0f;
		glm::vec2 m_Position = glm::vec2(0.0f);
		glm::vec2 m_Size = glm::vec2(1.0f);
		glm::vec4 m_Color = glm::vec4(1.0f);
	};

}