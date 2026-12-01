#include <glad/glad.h>
#include "Renderer.h"

#include <array>
#include <memory>

#include <glm/gtc/matrix_transform.hpp>

#include "VertexArray.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "Shader.h"
#include "../Core/Log.h"

namespace Engine
{
	static const char* s_QuadVertexShader = R"(
		#version 460 core
		layout(location = 0) in vec3 a_Position;
		layout(location = 1) in vec4 a_Color;

		uniform mat4 u_ViewProjection;

		out vec4 v_Color;

		void main()
		{
			v_Color = a_Color;
			gl_Position = u_ViewProjection * vec4(a_Position, 1.0);
		}
	)";

	static const char* s_QuadFragmentShader = R"(
		#version 460 core
		in vec4 v_Color;

		out vec4 o_Color;

		void main()
		{
			o_Color = v_Color;
		}
	)";

	struct QuadVertex
	{
		glm::vec3 Position;
		glm::vec4 Color;
	};

	struct RendererData
	{
		static constexpr uint32_t MaxQuads = 10000;
		static constexpr uint32_t MaxVertices = MaxQuads * 4;
		static constexpr uint32_t MaxIndices = MaxQuads * 6;

		std::shared_ptr<VertexArray> QuadVertexArray;
		std::shared_ptr<VertexBuffer> QuadVertexBuffer;
		std::shared_ptr<Shader> QuadShader;

		std::unique_ptr<QuadVertex[]> QuadVertexBufferBase;
		QuadVertex* QuadVertexBufferPtr = nullptr;
		uint32_t QuadIndexCount = 0;

		std::array<glm::vec4, 4> QuadVertexPositions = { {
			{ -0.5f, -0.5f, 0.0f, 1.0f },
			{  0.5f, -0.5f, 0.0f, 1.0f },
			{  0.5f,  0.5f, 0.0f, 1.0f },
			{ -0.5f,  0.5f, 0.0f, 1.0f }
		} };

		bool SceneActive = false;
		Renderer::Statistics Stats;
	};

	static std::unique_ptr<RendererData> s_Data;

	void Renderer::Init()
	{
		s_Data = std::make_unique<RendererData>();

		glEnable(GL_DEPTH_TEST);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		s_Data->QuadVertexArray = VertexArray::Create();

		s_Data->QuadVertexBuffer = VertexBuffer::Create(RendererData::MaxVertices * sizeof(QuadVertex));
		s_Data->QuadVertexBuffer->SetLayout({
			{ ShaderDataType::Float3, "a_Position" },
			{ ShaderDataType::Float4, "a_Color" }
		});
		s_Data->QuadVertexArray->AddVertexBuffer(s_Data->QuadVertexBuffer);

		s_Data->QuadVertexBufferBase = std::make_unique<QuadVertex[]>(RendererData::MaxVertices);

		std::unique_ptr<uint32_t[]> quadIndices = std::make_unique<uint32_t[]>(RendererData::MaxIndices);
		uint32_t offset = 0;
		for (uint32_t i = 0; i < RendererData::MaxIndices; i += 6)
		{
			quadIndices[i + 0] = offset + 0;
			quadIndices[i + 1] = offset + 1;
			quadIndices[i + 2] = offset + 2;

			quadIndices[i + 3] = offset + 2;
			quadIndices[i + 4] = offset + 3;
			quadIndices[i + 5] = offset + 0;

			offset += 4;
		}
		s_Data->QuadVertexArray->SetIndexBuffer(IndexBuffer::Create(quadIndices.get(), RendererData::MaxIndices));
		s_Data->QuadVertexArray->Unbind();

		s_Data->QuadShader = Shader::Create(s_QuadVertexShader, s_QuadFragmentShader);

		LOG_INFO("Renderer initialized: OpenGL {}, {}", (const char*)glGetString(GL_VERSION), (const char*)glGetString(GL_RENDERER));
	}

	void Renderer::Shutdown()
	{
		s_Data.reset();
	}

	void Renderer::SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height)
	{
		glViewport(x, y, width, height);
	}

	void Renderer::SetClearColor(const glm::vec4& color)
	{
		glClearColor(color.r, color.g, color.b, color.a);
	}

	void Renderer::Clear()
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void Renderer::BeginScene(const OrthographicCamera& camera)
	{
		if (s_Data->SceneActive)
			LOG_WARN("Renderer::BeginScene called twice without EndScene");

		s_Data->SceneActive = true;
		s_Data->QuadShader->Bind();
		s_Data->QuadShader->SetMat4("u_ViewProjection", camera.GetViewProjectionMatrix());

		StartBatch();
	}

	void Renderer::EndScene()
	{
		Flush();
		s_Data->SceneActive = false;
	}

	void Renderer::StartBatch()
	{
		s_Data->QuadVertexBufferPtr = s_Data->QuadVertexBufferBase.get();
		s_Data->QuadIndexCount = 0;
	}

	void Renderer::NextBatch()
	{
		Flush();
		StartBatch();
	}

	void Renderer::Flush()
	{
		if (s_Data->QuadIndexCount == 0)
			return;

		uint32_t dataSize = (uint32_t)((uint8_t*)s_Data->QuadVertexBufferPtr - (uint8_t*)s_Data->QuadVertexBufferBase.get());
		s_Data->QuadVertexBuffer->SetData(s_Data->QuadVertexBufferBase.get(), dataSize);

		s_Data->QuadShader->Bind();
		s_Data->QuadVertexArray->Bind();
		glDrawElements(GL_TRIANGLES, s_Data->QuadIndexCount, GL_UNSIGNED_INT, nullptr);
		s_Data->QuadVertexArray->Unbind();

		s_Data->Stats.DrawCalls++;
	}

	void Renderer::DrawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color)
	{
		DrawQuad({ position.x, position.y, 0.0f }, size, color);
	}

	void Renderer::DrawQuad(const glm::vec3& position, const glm::vec2& size, const glm::vec4& color)
	{
		glm::mat4 transform = glm::translate(glm::mat4(1.0f), position) *
			glm::scale(glm::mat4(1.0f), { size.x, size.y, 1.0f });

		DrawQuad(transform, color);
	}

	void Renderer::DrawQuad(const glm::mat4& transform, const glm::vec4& color)
	{
		if (!s_Data->SceneActive)
		{
			LOG_ERROR("Renderer::DrawQuad called outside of BeginScene/EndScene");
			return;
		}

		if (s_Data->QuadIndexCount >= RendererData::MaxIndices)
			NextBatch();

		for (const glm::vec4& vertexPosition : s_Data->QuadVertexPositions)
		{
			s_Data->QuadVertexBufferPtr->Position = transform * vertexPosition;
			s_Data->QuadVertexBufferPtr->Color = color;
			s_Data->QuadVertexBufferPtr++;
		}

		s_Data->QuadIndexCount += 6;
		s_Data->Stats.QuadCount++;
	}

	void Renderer::DrawRotatedQuad(const glm::vec2& position, const glm::vec2& size, float rotation, const glm::vec4& color)
	{
		DrawRotatedQuad({ position.x, position.y, 0.0f }, size, rotation, color);
	}

	void Renderer::DrawRotatedQuad(const glm::vec3& position, const glm::vec2& size, float rotation, const glm::vec4& color)
	{
		glm::mat4 transform = glm::translate(glm::mat4(1.0f), position) *
			glm::rotate(glm::mat4(1.0f), glm::radians(rotation), { 0.0f, 0.0f, 1.0f }) *
			glm::scale(glm::mat4(1.0f), { size.x, size.y, 1.0f });

		DrawQuad(transform, color);
	}

	void Renderer::DrawLine(const glm::vec2& start, const glm::vec2& end, const glm::vec4& color, float thickness)
	{
		glm::vec2 direction = end - start;
		float length = glm::length(direction);
		if (length <= 0.0001f)
			return;

		glm::vec2 center = start + direction * 0.5f;
		float angle = glm::degrees(std::atan2(direction.y, direction.x));

		DrawRotatedQuad(center, { length, thickness }, angle, color);
	}

	const Renderer::Statistics& Renderer::GetStats()
	{
		return s_Data->Stats;
	}

	void Renderer::ResetStats()
	{
		s_Data->Stats = {};
	}
}
