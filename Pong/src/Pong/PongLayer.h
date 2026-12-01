#pragma once
#include "Engine/Engine.h"

#include "Paddle.h"

namespace Pong {

	class PongLayer : public Engine::Layer
	{
	public:
		PongLayer();
		~PongLayer();

		void OnInit() override;
		void OnDestroy() override;
		void OnUpdate(Engine::TimeStep ts) override;
		void OnRender() override;
		void OnEvent(Engine::Event& e) override;
	private:
		Engine::OrthographicCamera m_Camera;
		Paddle m_Player1;
		Paddle m_Player2;
	};

}