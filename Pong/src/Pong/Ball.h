#pragma once
#include "Engine/Engine.h"

#include <glm/glm.hpp>

namespace Pong {
	class Ball
	{
	public:
		Ball() = default;
		~Ball() = default;
		void OnInit(const glm::vec2& pos = glm::vec2(0.0f), const glm::vec2& size = glm::vec2(0.1f));
		void OnUpdate(Engine::TimeStep ts);
		void OnRender();

		inline const glm::vec2& GetPosition() const { return m_Position; }
		inline const glm::vec2& GetSize() const { return m_Size; }
		inline const glm::vec2& GetVelocity() const { return m_Velocity; }

		inline void SetPosition(const glm::vec2& pos) { m_Position = pos; }
		inline void SetColor(const glm::vec4& color) { m_Color = color; };
		inline void SetVelocity(const glm::vec2& vel) { m_Velocity = vel; }
	private:
		float m_MoveSpeed = 1.0f;
		glm::vec2 m_Position = glm::vec2(0.0f);
		glm::vec2 m_Size = glm::vec2(1.0f);
		glm::vec4 m_Color = glm::vec4(1.0f);
	
		glm::vec2 m_Velocity = glm::vec2(0.0f,0.0f);
	};

}