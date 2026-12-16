#pragma once

#include <array>
#include <filesystem>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

#include <tiny_obj_c.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct Vertex
{
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 uv;
};

inline std::pair<std::vector<Vertex>, std::vector<uint16_t>> LoadSuzanne()
{
    std::vector<Vertex> vertices;
    std::vector<uint16_t> indices;

    tobj_scene_f scene;
    tobj_load_config cfg = tobj_default_config();
    tobj_diag diag = {0};

    std::string filePath =
        std::filesystem::canonical("/proc/self/exe").parent_path() / "resources" / "models" / "Suzanne.obj";

    if (tobj_load_obj_from_file_f(&scene, filePath.c_str(), &cfg, &diag) != TOBJ_OK)
    {
        throw std::runtime_error(diag.err);
    }

    std::map<std::array<int, 3>, uint16_t> seen;

    for (size_t s = 0; s < scene.num_shapes; s++)
    {
        const tobj_mesh_f *mesh = &scene.shapes[s].mesh;
        for (size_t i = 0; i < mesh->num_indices; i++)
        {
            tobj_index idx = mesh->indices[i];
            std::array<int, 3> key{idx.vertex_index, idx.normal_index, idx.texcoord_index};

            if (auto it = seen.find(key); it != seen.end())
            {
                indices.push_back(it->second);
                continue;
            }

            if (vertices.size() > UINT16_MAX)
                throw std::runtime_error("Too many vertices for uint16 indices");

            Vertex v{};
            const float *p = &scene.attrib.vertices.ptr[3 * idx.vertex_index];
            v.position = {p[0], p[1], p[2]};

            if (idx.normal_index >= 0)
            {
                const float *n = &scene.attrib.normals.ptr[3 * idx.normal_index];
                v.normal = {n[0], n[1], n[2]};
            }
            if (idx.texcoord_index >= 0)
            {
                const float *t = &scene.attrib.texcoords.ptr[2 * idx.texcoord_index];
                v.uv = {t[0], 1.0f - t[1]};
            }

            uint16_t newIndex = static_cast<uint16_t>(vertices.size());
            vertices.push_back(v);
            seen.emplace(key, newIndex);
            indices.push_back(newIndex);
        }
    }

    tobj_scene_free_f(&scene);
    tobj_diag_free(&diag, NULL);

    return {vertices, indices};
}
