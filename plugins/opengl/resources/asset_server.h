#ifndef _ASSET_SERVER_H
#define _ASSET_SERVER_H

#include <unordered_map>
#include <iostream>
#include <fstream>
#include <vector>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "component/texture.h"
#include "component/mesh3d.h"

struct ASSETSERVER {
public:
    std::unordered_map<const char*,Texture*> loaded_textures = std::unordered_map<const char*,Texture*>();
    std::unordered_map<const char*,Mesh3D*> loaded_meshes = std::unordered_map<const char*,Mesh3D*>();

    Mesh3D* load_mesh(const char* path) {
        if (loaded_meshes.find(path) != loaded_meshes.end()) {
            // std::cout << "Reused mesh successfully with path: " << path << "\n";
            return loaded_meshes[path];
        }

        loaded_meshes.insert({path,new Mesh3D()});
        std::vector<GLfloat> *vertexData = &loaded_meshes[path]->vertexData;

        std::vector<unsigned int> vIndices, uvIndices, nIndices;
        std::vector<glm::vec3> _vertices;
        std::vector<glm::vec2> _uvs;
        std::vector<glm::vec3> _normals;
        
        std::vector<glm::vec3> vertices;
        std::vector<glm::vec2> uvs;
        std::vector<glm::vec3> normals;

        FILE * file = fopen(path, "r");
        if( file == NULL ){
            std::cout << "Impossible to open the file !\n";
            return loaded_meshes[path];
        }

        while( 1 ) {
            char lineHeader[128];
            // read the first word of the line
            int res = fscanf(file, "%s", lineHeader);
            if (res == EOF) break; // EOF = End Of File. Quit the loop.

            if ( strcmp( lineHeader, "v" ) == 0 ){
                glm::vec3 vertex;
                fscanf(file, "%f %f %f\n", &vertex.x, &vertex.y, &vertex.z );
                _vertices.push_back(vertex);
            } else if ( strcmp( lineHeader, "vt" ) == 0 ) {
                glm::vec2 uv;
                fscanf(file, "%f %f\n", &uv.x, &uv.y );
                _uvs.push_back(uv);
            } else if ( strcmp( lineHeader, "vn" ) == 0 ) {
                glm::vec3 normal;
                fscanf(file, "%f %f %f\n", &normal.x, &normal.y, &normal.z );
                _normals.push_back(normal);
            } else if ( strcmp( lineHeader, "f" ) == 0 ){
                std::string vertex1, vertex2, vertex3;
                unsigned int vertexIndex[3], uvIndex[3], normalIndex[3];
                int matches = fscanf(file, "%d/%d/%d %d/%d/%d %d/%d/%d\n", &vertexIndex[0], &uvIndex[0], &normalIndex[0], &vertexIndex[1], &uvIndex[1], &normalIndex[1], &vertexIndex[2], &uvIndex[2], &normalIndex[2] );
                if (matches != 9){
                        std::cout << "File can't be read by our simple parser : ( Try exporting with other options )\n";
                    return loaded_meshes[path];
                }
                vIndices .push_back(vertexIndex[0]);
                vIndices .push_back(vertexIndex[1]);
                vIndices .push_back(vertexIndex[2]);
                uvIndices.push_back(uvIndex[0]);
                uvIndices.push_back(uvIndex[1]);
                uvIndices.push_back(uvIndex[2]);
                nIndices .push_back(normalIndex[0]);
                nIndices .push_back(normalIndex[1]);
                nIndices .push_back(normalIndex[2]);
            }
        }

        for( unsigned int i=0; i<vIndices.size(); i++ ) {
            vertices.push_back(_vertices[vIndices[i] - 1]);
        }

        for( unsigned int i=0; i<vIndices.size(); i++ ) {
            normals.push_back(_normals[nIndices[i] - 1]);
        }

        for( unsigned int i=0; i<vIndices.size(); i++ ) {
            uvs.push_back(_uvs[uvIndices[i] - 1]);
        }

        for (size_t index = 0; index < vertices.size(); index++) {
            vertexData->push_back(vertices[index].x);
            vertexData->push_back(vertices[index].y);
            vertexData->push_back(vertices[index].z);

            vertexData->push_back(uvs[index].x);
            vertexData->push_back(uvs[index].y);
            
            vertexData->push_back(normals[index].x);
            vertexData->push_back(normals[index].y);
            vertexData->push_back(normals[index].z);
        }
        
        loaded_meshes[path]->vertexDataSize = vertexData->size();
        loaded_meshes[path]->size = vertexData->size() / 8;

        std::cout << "ASSETLOADING::SUCCESS::MESH::PATH // " << path << "\n";

        loaded_meshes[path]->source = path;

        return loaded_meshes[path];
    };

    Texture* load_texture_to_cpu(const char* path) {
        if (loaded_textures.find(path) != loaded_textures.end()) {
            // std::cout << "Reused Texture successfully with path: " << path << "\n";
            return loaded_textures[path];
        }
        
        loaded_textures.insert({path,new Texture()});
        stbi_set_flip_vertically_on_load(true);
        loaded_textures[path]->bytes = stbi_load(path, &loaded_textures[path]->width, &loaded_textures[path]->height, &loaded_textures[path]->channels, 0);
        loaded_textures[path]->source = path;

        std::cout << "ASSETLOADING::SUCCESS::TEXTURE::PATH // " << path << "\n";
        return loaded_textures[path];
    }

    void load_texture_to_gpu(const char* path) {
        if (loaded_textures.find(path) == loaded_textures.end()) {
            load_texture_to_cpu(path);
        }

        Texture* texture = loaded_textures[path];

        if (texture->onGpu) return;

        texture->onGpu = true;

        // glActiveTexture(GL_TEXTURE0);
        glGenTextures(1, &texture->storageID);
        glBindTexture(GL_TEXTURE_2D, texture->storageID);

        // BASE PARAMETERS
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        //CREATE TEXTURE ON THE GPU
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, texture->width, texture->height, 0, GL_RGB, GL_UNSIGNED_BYTE, texture->bytes);
    }

    void unload_all_textures() {
        for (auto pair : loaded_textures) {
            delete pair.second;
            loaded_textures.erase(pair.first);
        }

    }

    void unload_all_meshes() {       
        for (auto pair : loaded_meshes) {
            if (pair.second->onGpu) {
                glDeleteVertexArrays(1,&pair.second->vao);
                glDeleteBuffers(1,&pair.second->vbo);
                pair.second->onGpu = false;
            }

            delete pair.second;
            loaded_meshes.erase(pair.first);
        }
    }
};

#endif