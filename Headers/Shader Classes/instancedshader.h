#ifndef INSTANCED_SHADER_H
#define INSTANCED_SHADER_H

#include "shader.h"
#include "../camera.h"
#include "../model.h"
#include "../mesh.h"
#include "../textureutils.h"

class InstancedShader : public Shader {
	friend class Renderer;

protected:

	Texture2D perlinNoise{ "images/perlin.png" };
	Texture2D yellowGrass{ "images/grassyellow.png" };

	void setTexture(unsigned int textureIndex, TextureUtils::TextureType type) {
		glActiveTexture(GL_TEXTURE0 + (int)type);
		if (type == TextureUtils::TextureType::skybox) {
			glBindTexture(GL_TEXTURE_CUBE_MAP, textureIndex);
		}
		else {
			glBindTexture(GL_TEXTURE_2D, textureIndex);
		}
	}

	void renderModel(int dim, const Model& model, const TextureUtils::DefaultTextures2D& defaultTextures) {
		setInt("dim", dim);
		setFloat("time", glfwGetTime());
;		for (const Mesh& mesh : model.getMeshes()) {
			glBindVertexArray(mesh.mVAO);
			setTexture(mesh.getFirstDiffuseMap(), TextureUtils::TextureType::diffuse);
			setTexture(perlinNoise.mTex, TextureUtils::TextureType::emission);
			setTexture(yellowGrass.mTex, TextureUtils::TextureType::specular);
			glDrawElementsInstanced(GL_TRIANGLES, mesh.mVertexCount, GL_UNSIGNED_INT, 0, dim * dim);
		}
	}

public:
	InstancedShader(std::string_view vertPath, std::string_view fragPath) : Shader{ vertPath, fragPath } {
		use();
		setInt("diffuseMap", (int)TextureUtils::TextureType::diffuse);
		setInt("perlinNoise", (int)TextureUtils::TextureType::emission);
		setInt("yellowTex", (int)TextureUtils::TextureType::specular);

		unsigned int lights_index = glGetUniformBlockIndex(mID, "Matrices");
		glUniformBlockBinding(mID, lights_index, 0);
	}
};

#endif