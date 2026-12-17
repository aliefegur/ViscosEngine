#include "OpenGLVertexInput.h"

namespace Viscos {

	OpenGLVertexInput::OpenGLVertexInput()
	{
		glCreateVertexArrays(1, &m_VAO);
	}

	OpenGLVertexInput::~OpenGLVertexInput()
	{
		glDeleteVertexArrays(1, &m_VAO);
		m_VAO = NULL;
	}

	void OpenGLVertexInput::AddVertexBuffer(VertexBuffer& buffer, VertexBufferLayout& layout)
	{
		Bind();

		buffer.Bind(static_cast<uint32_t>(layout.GetStride()), m_NextBindingIndex, 0);
		
		// Vertex attributes
		for (const auto& attrib : layout.GetAttributes())
		{
			GLenum type;
			switch (attrib.Type)
			{
			case VertexAttribute::Type::Float32: type = GL_FLOAT; break;
			case VertexAttribute::Type::Int32: type = GL_INT; break;
			case VertexAttribute::Type::UInt32: type = GL_UNSIGNED_INT; break;
			case VertexAttribute::Type::Int16: type = GL_SHORT; break;
			case VertexAttribute::Type::UInt16: type = GL_UNSIGNED_SHORT; break;
			case VertexAttribute::Type::Int8: type = GL_BYTE; break;
			case VertexAttribute::Type::UInt8: type = GL_UNSIGNED_BYTE; break;
			}

			if (attrib.Type == VertexAttribute::Type::Float32 || attrib.Normalized)
			{
				glVertexAttribFormat(
					attrib.Location,
					attrib.ComponentCount,
					type,
					attrib.Normalized ? GL_TRUE : GL_FALSE,
					static_cast<GLuint>(attrib.Offset)
				);
			}
			else
			{
				glVertexAttribIFormat(
					attrib.Location,
					attrib.ComponentCount,
					type,
					static_cast<GLuint>(attrib.Offset)
				);
			}

			glEnableVertexAttribArray(attrib.Location);
		}
	}

	void OpenGLVertexInput::SetIndexBuffer(IndexBuffer& buffer)
	{
		Bind();
		buffer.Bind();
		VertexInput::SetIndexBuffer(buffer);
	}

	void OpenGLVertexInput::Build(const Shader& vertexShader)
	{
	}

	void OpenGLVertexInput::Bind()
	{
		glBindVertexArray(m_VAO);
	}

}
