#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Environment/Mesh.h"
#include "shaders/Shader.h"
#include "Core/Texture.h"

class Renderer
{
public:
    void Draw(
        const Mesh& mesh,
        const Shader& shader,
        const glm::mat4& model,
        const glm::mat4& view,
        const glm::mat4& projection,
        const glm::vec3& viewPos,
        const glm::vec3& color = glm::vec3(1.0f),
        const Texture * texture = nullptr,
        const glm::vec2 & uvScale = glm::vec2(1.0f, 1.0f)
    ) const
    {
        shader.Use();

        glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(glGetUniformLocation(shader.ID, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(shader.ID, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        glUniform3fv(glGetUniformLocation(shader.ID, "viewPos"), 1, glm::value_ptr(viewPos));
        glUniform3fv(glGetUniformLocation(shader.ID, "uColor"), 1, glm::value_ptr(color));
        glUniform2fv(glGetUniformLocation(shader.ID, "uUvScale"), 1, glm::value_ptr(uvScale));
        glUniform1i(glGetUniformLocation(shader.ID, "uTexture"), 0);

        if (texture != nullptr)
            texture->Bind(0);
        else
            defaultWhiteTexture.Bind(0);

        mesh.Draw();
    }

private:
    Texture defaultWhiteTexture;
};