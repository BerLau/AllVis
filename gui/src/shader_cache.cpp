#include "../include/shader_cache.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <functional>

namespace Rendering {

ShaderCache::ShaderCache(const std::string& cache_dir) 
    : cache_directory(cache_dir) {
    // Create cache directory if it doesn't exist
    try {
        std::filesystem::create_directories(cache_directory);
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Failed to create shader cache directory: " << e.what() << std::endl;
    }
}

std::string ShaderCache::get_shader_hash(const std::string& source) const {
    // Simple hash function for the source code
    std::hash<std::string> hasher;
    size_t hash = hasher(source);
    
    std::stringstream ss;
    ss << std::hex << hash;
    return ss.str();
}

std::string ShaderCache::get_cache_path(const std::string& hash) const {
    return cache_directory + "/" + hash + ".cache";
}

bool ShaderCache::is_cached(const std::string& hash) const {
    return std::filesystem::exists(get_cache_path(hash));
}

void ShaderCache::cache_shader(const std::string& source, GLuint shader_id) {
    std::string hash = get_shader_hash(source);
    std::string cache_path = get_cache_path(hash);
    
    // Get shader binary
    GLint binary_length = 0;
    glGetShaderiv(shader_id, GL_SHADER_SOURCE_LENGTH, &binary_length);
    
    if (binary_length > 0) {
        std::vector<char> binary(binary_length);
        GLsizei actual_length = 0;
        glGetShaderSource(shader_id, binary_length, &actual_length, binary.data());
        
        // Write to cache file
        std::ofstream cache_file(cache_path, std::ios::binary);
        if (cache_file.is_open()) {
            cache_file.write(binary.data(), actual_length);
            cache_file.close();
            cache_map[hash] = cache_path;
        }
    }
}

GLuint ShaderCache::load_cached_shader(const std::string& source, GLenum shader_type) {
    std::string hash = get_shader_hash(source);
    
    if (!is_cached(hash)) {
        return 0; // Not cached
    }
    
    std::string cache_path = get_cache_path(hash);
    std::ifstream cache_file(cache_path, std::ios::binary);
    
    if (!cache_file.is_open()) {
        return 0;
    }
    
    // Read cached source (for now, we'll just compile from source)
    // In a more advanced implementation, we could cache compiled binaries
    // For simplicity, we're just indicating that we have the shader cached
    cache_file.close();
    
    // Since OpenGL shader binary caching is complex and driver-dependent,
    // we'll use this as a fast-path indicator but still compile from source
    return 0; // Return 0 to indicate we should compile from source
}

void ShaderCache::clear_cache() {
    try {
        std::filesystem::remove_all(cache_directory);
        std::filesystem::create_directories(cache_directory);
        cache_map.clear();
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Failed to clear shader cache: " << e.what() << std::endl;
    }
}

size_t ShaderCache::get_cache_size() const {
    return cache_map.size();
}

void ShaderCache::print_cache_stats() const {
    std::cout << "Shader Cache Statistics:" << std::endl;
    std::cout << "  Cached shaders: " << cache_map.size() << std::endl;
    std::cout << "  Cache directory: " << cache_directory << std::endl;
}

} // namespace Rendering