#pragma once
#ifndef SHADER_CACHE_H
#define SHADER_CACHE_H

#include <string>
#include <unordered_map>
#include <filesystem>
#include <fstream>
#include <glad/glad.h>

namespace Rendering {

class ShaderCache {
private:
    std::string cache_directory;
    std::unordered_map<std::string, std::string> cache_map;
    
    std::string get_shader_hash(const std::string& source) const;
    std::string get_cache_path(const std::string& hash) const;
    bool is_cached(const std::string& hash) const;
    
public:
    ShaderCache(const std::string& cache_dir = "./shader_cache");
    ~ShaderCache() = default;
    
    // Cache compiled shader binary
    void cache_shader(const std::string& source, GLuint shader_id);
    
    // Load shader from cache if available
    GLuint load_cached_shader(const std::string& source, GLenum shader_type);
    
    // Clear cache
    void clear_cache();
    
    // Get cache statistics
    size_t get_cache_size() const;
    void print_cache_stats() const;
};

} // namespace Rendering

#endif // SHADER_CACHE_H