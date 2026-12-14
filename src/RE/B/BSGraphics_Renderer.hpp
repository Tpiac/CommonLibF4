#pragma once

#include "RE/B/BSGraphics_RendererData.hpp"

namespace RE::BSGraphics
{
	class Buffer;
	class DynamicTriShape;
	class DynamicTriShapeDrawData;
	class IndexBuffer;
	class TriShape;
	class VertexBuffer;

	class Renderer
	{
	public:
		using ResetRenderTargetsType = void (*)();

		void IncRef(Buffer* a_vertexBuffer)
		{
			using FuncType = decltype(&BSGraphics::Renderer::IncRef);
			static const auto FUNC = REL::Relocation<FuncType>(ID::BSGraphics::Renderer::IncRef);
			std::invoke(FUNC, this, a_vertexBuffer);
		}

		void DecRef(Buffer* a_vertexBuffer)
		{
			using FuncType = decltype(&BSGraphics::Renderer::DecRef);
			static const auto FUNC = REL::Relocation<FuncType>(ID::BSGraphics::Renderer::DecRef);
			std::invoke(FUNC, this, a_vertexBuffer);
		}

		void Begin(std::uint32_t a_windowID)
		{
			using FuncType = decltype(&BSGraphics::Renderer::Begin);
			static const auto FUNC = REL::Relocation<FuncType>(ID::BSGraphics::Renderer::Begin);
			std::invoke(FUNC, this, a_windowID);
		}

		void End()
		{
			using FuncType = decltype(&BSGraphics::Renderer::End);
			static const auto FUNC = REL::Relocation<FuncType>(ID::BSGraphics::Renderer::End);
			std::invoke(FUNC, this);
		}

		void DrawTriShape(TriShape* a_shape, std::uint32_t a_startIndex, std::uint32_t a_numTriangles)
		{
			using FuncType = decltype(&BSGraphics::Renderer::DrawTriShape);
			static const auto FUNC = REL::Relocation<FuncType>(ID::BSGraphics::Renderer::DrawTriShape);
			std::invoke(FUNC, this, a_shape, a_startIndex, a_numTriangles);
		}

		// A null index buffer draws with the shape's own.
		void DrawTriShapeIndexed(
			TriShape* a_shape,
			std::uint32_t a_startIndex,
			std::uint32_t a_numTriangles,
			IndexBuffer* a_indexBuffer)
		{
			using FuncType = decltype(&BSGraphics::Renderer::DrawTriShapeIndexed);
			static const auto FUNC = REL::Relocation<FuncType>(ID::BSGraphics::Renderer::DrawTriShapeIndexed);
			std::invoke(FUNC, this, a_shape, a_startIndex, a_numTriangles, a_indexBuffer);
		}

		void DrawTriShapeLargeIndices(TriShape* a_shape, std::uint32_t a_startIndex, std::uint32_t a_numTriangles)
		{
			using FuncType = decltype(&BSGraphics::Renderer::DrawTriShapeLargeIndices);
			static const auto FUNC = REL::Relocation<FuncType>(ID::BSGraphics::Renderer::DrawTriShapeLargeIndices);
			std::invoke(FUNC, this, a_shape, a_startIndex, a_numTriangles);
		}

		// A non-null instance buffer binds as the second vertex stream.
		void DrawInstancedTriShape(
			TriShape* a_shape,
			std::uint32_t a_startIndex,
			std::uint32_t a_numTriangles,
			std::uint32_t a_instanceCount,
			std::uint64_t a_vertexDesc,
			VertexBuffer* a_instanceBuffer)
		{
			using FuncType = decltype(&BSGraphics::Renderer::DrawInstancedTriShape);
			static const auto FUNC = REL::Relocation<FuncType>(ID::BSGraphics::Renderer::DrawInstancedTriShape);
			std::invoke(FUNC, this, a_shape, a_startIndex, a_numTriangles, a_instanceCount, a_vertexDesc, a_instanceBuffer);
		}

		void DrawDynamicTriShape(
			DynamicTriShape* a_shape,
			DynamicTriShapeDrawData& a_drawData,
			std::uint32_t a_startIndex,
			std::uint32_t a_numTriangles,
			IndexBuffer* a_indexBuffer)
		{
			using FuncType = decltype(&BSGraphics::Renderer::DrawDynamicTriShape);
			static const auto FUNC = REL::Relocation<FuncType>(ID::BSGraphics::Renderer::DrawDynamicTriShape);
			std::invoke(FUNC, this, a_shape, a_drawData, a_startIndex, a_numTriangles, a_indexBuffer);
		}

		// Draws quads of four 48-byte vertices.
		void DrawParticleShaderTriShape(const void* a_vertices, std::uint32_t a_vertexCount)
		{
			using FuncType = decltype(&BSGraphics::Renderer::DrawParticleShaderTriShape);
			static const auto FUNC = REL::Relocation<FuncType>(ID::BSGraphics::Renderer::DrawParticleShaderTriShape);
			std::invoke(FUNC, this, a_vertices, a_vertexCount);
		}

		// Replays a null-terminated array of command-buffer records.
		void ProcessCommandBuffer(char** a_records)
		{
			using FuncType = decltype(&BSGraphics::Renderer::ProcessCommandBuffer);
			static const auto FUNC = REL::Relocation<FuncType>(ID::BSGraphics::Renderer::ProcessCommandBuffer);
			std::invoke(FUNC, this, a_records);
		}

		// members
		bool skipNextPresent;						// 0x00
		ResetRenderTargetsType* resetRenderTargets; // 0x08
		RendererData data;							// 0x10
	};

	static_assert(sizeof(Renderer) == 0x25D0);
}
