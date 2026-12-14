#pragma once
// Switch 2: the GLSL the deko3d renderer writes for uam (OpenGL dialect, shader_translate.cpp) made
// acceptable to glslang's Vulkan rules, whose SPIR-V uam2rt compiles. Shared by the NRO
// (uam2rt_api.cpp) and the host check (dksh_host/uam_cli.cpp) so both compile the same text.
//   - gl_VertexID / gl_InstanceID are gl_VertexIndex / gl_InstanceIndex in Vulkan GLSL
//     (with no base vertex or instance, as deko3d draws, they are the same numbers);
//   - Tint writes gl_PointSize = 1.0 in every vertex shader. In SPIR-V that is the PointSize
//     built-in, which NAK (uam2rt's compiler) refuses ("Invalid varying slot"). Nothing draws
//     points, so the write is dropped.
#include <string>

namespace swdk_s2 {
inline std::string vulkan_glsl(const char* glsl) {
    std::string s(glsl);
    for (size_t at = s.find("gl_PointSize"); at != std::string::npos; at = s.find("gl_PointSize", at)) {
        const size_t semi = s.find(';', at);
        const size_t eq = s.find('=', at);
        if (semi == std::string::npos || eq == std::string::npos || eq > semi) {
            at += 12;
            continue;
        }
        s.erase(at, semi + 1 - at);
    }
    static const char kDefines[] =
        "#define gl_VertexID gl_VertexIndex\n"
        "#define gl_InstanceID gl_InstanceIndex\n";
    size_t at = 0;
    if (s.compare(0, 8, "#version") == 0) {
        at = s.find('\n');
        at = at == std::string::npos ? s.size() : at + 1;
        while (s.compare(at, 10, "#extension") == 0) {
            const size_t nl = s.find('\n', at);
            at = nl == std::string::npos ? s.size() : nl + 1;
        }
    }
    s.insert(at, kDefines);
    return s;
}
}  // namespace swdk_s2
