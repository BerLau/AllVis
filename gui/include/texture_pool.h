#pragma once
#ifndef TEXTURE_POOL_H
#define TEXTURE_POOL_H

#include <glad/glad.h>
#include <vector>
#include <queue>
#include <unordered_map>
#include <memory>

namespace Rendering {

struct TextureSpec {
    GLenum target = GL_TEXTURE_2D;
    GLint width = 0;
    GLint height = 0;
    GLenum internal_format = GL_RGBA8;
    GLenum format = GL_RGBA;
    GLenum type = GL_UNSIGNED_BYTE;
    
    bool operator==(const TextureSpec& other) const {
        return target == other.target && 
               width == other.width && 
               height == other.height &&
               internal_format == other.internal_format &&
               format == other.format &&
               type == other.type;
    }
};

struct TextureSpecHash {
    size_t operator()(const TextureSpec& spec) const {
        size_t h1 = std::hash<GLenum>{}(spec.target);
        size_t h2 = std::hash<GLint>{}(spec.width);
        size_t h3 = std::hash<GLint>{}(spec.height);
        size_t h4 = std::hash<GLenum>{}(spec.internal_format);
        size_t h5 = std::hash<GLenum>{}(spec.format);
        size_t h6 = std::hash<GLenum>{}(spec.type);
        
        // Combine hashes
        return h1 ^ (h2 << 1) ^ (h3 << 2) ^ (h4 << 3) ^ (h5 << 4) ^ (h6 << 5);
    }
};

class TexturePool {
private:
    std::unordered_map<TextureSpec, std::queue<GLuint>, TextureSpecHash> available_textures;
    std::unordered_map<GLuint, TextureSpec> active_textures;
    size_t max_pool_size;
    size_t current_pool_size;
    
public:
    TexturePool(size_t max_size = 100);
    ~TexturePool();
    
    // Get texture from pool or create new one
    GLuint acquire_texture(const TextureSpec& spec);
    
    // Return texture to pool
    void release_texture(GLuint texture_id);
    
    // Clear entire pool
    void clear_pool();
    
    // Get pool statistics
    size_t get_pool_size() const { return current_pool_size; }
    size_t get_active_textures() const { return active_textures.size(); }
    void print_pool_stats() const;
    
private:
    GLuint create_texture(const TextureSpec& spec);
    void cleanup_excess_textures();
};

// Global texture pool instance
extern TexturePool g_texture_pool;

} // namespace Rendering

#endif // TEXTURE_POOL_H